#include "EclipseLocalizationLibrary.h"
#include "EclipseSaveGame.h"
#include "Kismet/GameplayStatics.h"

namespace
{
    FName GCachedLanguageCode = NAME_None;
    bool bLanguageCacheInitialized = false;
    float GCachedLookSensitivity = -1.0f;

    UEclipseSaveGame* LoadLocalizationSave()
    {
        if (!UGameplayStatics::DoesSaveGameExist(TEXT("EclipseSaveSlot"), 0)) return nullptr;
        return Cast<UEclipseSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("EclipseSaveSlot"), 0));
    }

    const TArray<FName>& SupportedLanguages()
    {
        static const TArray<FName> Languages = {
            TEXT("en"), TEXT("ar"), TEXT("es"), TEXT("fr"), TEXT("de"), TEXT("tr"),
            TEXT("pt"), TEXT("it"), TEXT("ru"), TEXT("ja"), TEXT("zh"), TEXT("ko")
        };
        return Languages;
    }

    TMap<FName, FString> MakeRow(
        const TCHAR* En, const TCHAR* Ar, const TCHAR* Es, const TCHAR* Fr,
        const TCHAR* De, const TCHAR* Tr, const TCHAR* Pt, const TCHAR* It,
        const TCHAR* Ru, const TCHAR* Ja, const TCHAR* Zh, const TCHAR* Ko)
    {
        return {
            {TEXT("en"), En}, {TEXT("ar"), Ar}, {TEXT("es"), Es}, {TEXT("fr"), Fr},
            {TEXT("de"), De}, {TEXT("tr"), Tr}, {TEXT("pt"), Pt}, {TEXT("it"), It},
            {TEXT("ru"), Ru}, {TEXT("ja"), Ja}, {TEXT("zh"), Zh}, {TEXT("ko"), Ko}
        };
    }

    const TMap<FName, TMap<FName, FString>>& TranslationTable()
    {
        static const TMap<FName, TMap<FName, FString>> Table = {
            {TEXT("vitality"), MakeRow(TEXT("VITALITY"), TEXT("الحيوية"), TEXT("VITALIDAD"), TEXT("VITALITÉ"), TEXT("LEBEN"), TEXT("CAN"), TEXT("VITALIDADE"), TEXT("VITALITÀ"), TEXT("ЖИЗНЬ"), TEXT("生命力"), TEXT("生命值"), TEXT("생명력"))},
            {TEXT("endurance"), MakeRow(TEXT("ENDURANCE"), TEXT("التحمل"), TEXT("RESISTENCIA"), TEXT("ENDURANCE"), TEXT("AUSDAUER"), TEXT("DAYANIKLILIK"), TEXT("RESISTÊNCIA"), TEXT("RESISTENZA"), TEXT("ВЫНОСЛИВОСТЬ"), TEXT("スタミナ"), TEXT("耐力"), TEXT("지구력"))},
            {TEXT("dodge"), MakeRow(TEXT("DODGE"), TEXT("مراوغة"), TEXT("ESQUIVAR"), TEXT("ESQUIVER"), TEXT("AUSWEICHEN"), TEXT("KAÇIN"), TEXT("ESQUIVAR"), TEXT("SCHIVATA"), TEXT("УКЛОНЕНИЕ"), TEXT("回避"), TEXT("闪避"), TEXT("회피"))},
            {TEXT("lock"), MakeRow(TEXT("LOCK"), TEXT("تثبيت"), TEXT("FIJAR"), TEXT("CIBLER"), TEXT("ZIELEN"), TEXT("KİLİT"), TEXT("TRAVAR"), TEXT("BLOCCA"), TEXT("ЗАХВАТ"), TEXT("ロック"), TEXT("锁定"), TEXT("고정"))},
            {TEXT("light"), MakeRow(TEXT("LIGHT"), TEXT("هجوم خفيف"), TEXT("LIGERO"), TEXT("LÉGER"), TEXT("LEICHT"), TEXT("HAFİF"), TEXT("LEVE"), TEXT("LEGGERO"), TEXT("ЛЁГКАЯ"), TEXT("弱攻撃"), TEXT("轻攻击"), TEXT("약공격"))},
            {TEXT("heavy"), MakeRow(TEXT("HEAVY"), TEXT("هجوم ثقيل"), TEXT("PESADO"), TEXT("LOURD"), TEXT("SCHWER"), TEXT("AĞIR"), TEXT("PESADO"), TEXT("PESANTE"), TEXT("ТЯЖЁЛАЯ"), TEXT("強攻撃"), TEXT("重攻击"), TEXT("강공격"))},
            {TEXT("parry"), MakeRow(TEXT("PARRY"), TEXT("صد"), TEXT("PARADA"), TEXT("PARRADE"), TEXT("PARRIEREN"), TEXT("KARŞILAMA"), TEXT("APARAR"), TEXT("PARRATA"), TEXT("ПАРИРОВАНИЕ"), TEXT("パリィ"), TEXT("弹反"), TEXT("패링"))},
            {TEXT("guard"), MakeRow(TEXT("GUARD"), TEXT("حراسة"), TEXT("GUARDIA"), TEXT("GARDE"), TEXT("BLOCKEN"), TEXT("SAVUNMA"), TEXT("DEFESA"), TEXT("DIFESA"), TEXT("ЗАЩИТА"), TEXT("ガード"), TEXT("防御"), TEXT("방어"))},
            {TEXT("guard_on"), MakeRow(TEXT("GUARD ON"), TEXT("الحراسة مفعلة"), TEXT("GUARDIA ACTIVA"), TEXT("GARDE ACTIVE"), TEXT("BLOCK AKTIV"), TEXT("SAVUNMA AÇIK"), TEXT("DEFESA ATIVA"), TEXT("DIFESA ATTIVA"), TEXT("ЗАЩИТА ВКЛ."), TEXT("ガード中"), TEXT("防御中"), TEXT("방어 중"))},
            {TEXT("flask"), MakeRow(TEXT("FLASK"), TEXT("قارورة"), TEXT("FRASCO"), TEXT("FIOLE"), TEXT("FLASCHE"), TEXT("ŞİŞE"), TEXT("FRASCO"), TEXT("FIALETTA"), TEXT("ФЛЯГА"), TEXT("聖杯瓶"), TEXT("圣杯瓶"), TEXT("성배병"))},
            {TEXT("menu"), MakeRow(TEXT("MENU"), TEXT("القائمة"), TEXT("MENÚ"), TEXT("MENU"), TEXT("MENÜ"), TEXT("MENÜ"), TEXT("MENU"), TEXT("MENU"), TEXT("МЕНЮ"), TEXT("メニュー"), TEXT("菜单"), TEXT("메뉴"))},
            {TEXT("inventory"), MakeRow(TEXT("INVENTORY"), TEXT("الحقيبة"), TEXT("INVENTARIO"), TEXT("INVENTAIRE"), TEXT("INVENTAR"), TEXT("ENVANTER"), TEXT("INVENTÁRIO"), TEXT("INVENTARIO"), TEXT("ИНВЕНТАРЬ"), TEXT("所持品"), TEXT("物品栏"), TEXT("인벤토리"))},
            {TEXT("equipment"), MakeRow(TEXT("EQUIPMENT"), TEXT("المعدات"), TEXT("EQUIPO"), TEXT("ÉQUIPEMENT"), TEXT("AUSRÜSTUNG"), TEXT("EKİPMAN"), TEXT("EQUIPAMENTO"), TEXT("EQUIPAGGIAMENTO"), TEXT("СНАРЯЖЕНИЕ"), TEXT("装備"), TEXT("装备"), TEXT("장비"))},
            {TEXT("status"), MakeRow(TEXT("CHARACTER STATUS"), TEXT("حالة الشخصية"), TEXT("ESTADO DEL PERSONAJE"), TEXT("ÉTAT DU PERSONNAGE"), TEXT("CHARAKTERSTATUS"), TEXT("KARAKTER DURUMU"), TEXT("ESTADO DO PERSONAGEM"), TEXT("STATO PERSONAGGIO"), TEXT("СОСТОЯНИЕ ПЕРСОНАЖА"), TEXT("キャラクター状態"), TEXT("角色状态"), TEXT("캐릭터 상태"))},
            {TEXT("world_map"), MakeRow(TEXT("WORLD MAP"), TEXT("خريطة العالم"), TEXT("MAPA DEL MUNDO"), TEXT("CARTE DU MONDE"), TEXT("WELTKARTE"), TEXT("DÜNYA HARİTASI"), TEXT("MAPA-MÚNDI"), TEXT("MAPPA DEL MONDO"), TEXT("КАРТА МИРА"), TEXT("ワールドマップ"), TEXT("世界地图"), TEXT("세계 지도"))},
            {TEXT("settings"), MakeRow(TEXT("SETTINGS"), TEXT("الإعدادات"), TEXT("AJUSTES"), TEXT("PARAMÈTRES"), TEXT("EINSTELLUNGEN"), TEXT("AYARLAR"), TEXT("CONFIGURAÇÕES"), TEXT("IMPOSTAZIONI"), TEXT("НАСТРОЙКИ"), TEXT("設定"), TEXT("设置"), TEXT("설정"))},
            {TEXT("return_game"), MakeRow(TEXT("RETURN TO GAME"), TEXT("العودة إلى اللعبة"), TEXT("VOLVER AL JUEGO"), TEXT("RETOUR AU JEU"), TEXT("ZURÜCK ZUM SPIEL"), TEXT("OYUNA DÖN"), TEXT("VOLTAR AO JOGO"), TEXT("TORNA AL GIOCO"), TEXT("ВЕРНУТЬСЯ В ИГРУ"), TEXT("ゲームに戻る"), TEXT("返回游戏"), TEXT("게임으로 돌아가기"))},
            {TEXT("return"), MakeRow(TEXT("RETURN"), TEXT("رجوع"), TEXT("VOLVER"), TEXT("RETOUR"), TEXT("ZURÜCK"), TEXT("GERİ"), TEXT("VOLTAR"), TEXT("INDIETRO"), TEXT("НАЗАД"), TEXT("戻る"), TEXT("返回"), TEXT("돌아가기"))},
            {TEXT("language"), MakeRow(TEXT("LANGUAGE"), TEXT("اللغة"), TEXT("IDIOMA"), TEXT("LANGUE"), TEXT("SPRACHE"), TEXT("DİL"), TEXT("IDIOMA"), TEXT("LINGUA"), TEXT("ЯЗЫК"), TEXT("言語"), TEXT("语言"), TEXT("언어"))},
            {TEXT("current_position"), MakeRow(TEXT("CURRENT POSITION"), TEXT("الموقع الحالي"), TEXT("POSICIÓN ACTUAL"), TEXT("POSITION ACTUELLE"), TEXT("AKTUELLE POSITION"), TEXT("MEVCUT KONUM"), TEXT("POSIÇÃO ATUAL"), TEXT("POSIZIONE ATTUALE"), TEXT("ТЕКУЩАЯ ПОЗИЦИЯ"), TEXT("現在位置"), TEXT("当前位置"), TEXT("현재 위치"))},
            {TEXT("regions_discovered"), MakeRow(TEXT("REGIONS DISCOVERED"), TEXT("المناطق المكتشفة"), TEXT("REGIONES DESCUBIERTAS"), TEXT("RÉGIONS DÉCOUVERTES"), TEXT("ENTDECKTE REGIONEN"), TEXT("KEŞFEDİLEN BÖLGELER"), TEXT("REGIÕES DESCOBERTAS"), TEXT("REGIONI SCOPERTE"), TEXT("ОТКРЫТЫЕ ОБЛАСТИ"), TEXT("発見した地域"), TEXT("已探索区域"), TEXT("발견한 지역"))},
            {TEXT("map_markers"), MakeRow(TEXT("MAP MARKERS"), TEXT("علامات الخريطة"), TEXT("MARCADORES"), TEXT("REPÈRES"), TEXT("KARTENMARKER"), TEXT("HARİTA İŞARETLERİ"), TEXT("MARCADORES"), TEXT("SEGNAPOSTI"), TEXT("МЕТКИ КАРТЫ"), TEXT("マップマーカー"), TEXT("地图标记"), TEXT("지도 표식"))},
            {TEXT("phase_transition"), MakeRow(TEXT("PHASE TRANSITION"), TEXT("انتقال المرحلة"), TEXT("CAMBIO DE FASE"), TEXT("TRANSITION DE PHASE"), TEXT("PHASENWECHSEL"), TEXT("AŞAMA GEÇİŞİ"), TEXT("TRANSIÇÃO DE FASE"), TEXT("TRANSIZIONE FASE"), TEXT("СМЕНА ФАЗЫ"), TEXT("フェーズ移行"), TEXT("阶段转换"), TEXT("페이즈 전환"))},
            {TEXT("slowed"), MakeRow(TEXT("SLOWED"), TEXT("تباطؤ"), TEXT("RALENTIZADO"), TEXT("RALENTI"), TEXT("VERLANGSAMT"), TEXT("YAVAŞLADI"), TEXT("LENTO"), TEXT("RALLENTATO"), TEXT("ЗАМЕДЛЕН"), TEXT("減速"), TEXT("减速"), TEXT("감속"))},
            {TEXT("language_name"), MakeRow(TEXT("English"), TEXT("العربية"), TEXT("Español"), TEXT("Français"), TEXT("Deutsch"), TEXT("Türkçe"), TEXT("Português"), TEXT("Italiano"), TEXT("Русский"), TEXT("日本語"), TEXT("简体中文"), TEXT("한국어"))},
            {TEXT("choose_section"), MakeRow(TEXT("Choose a section."), TEXT("اختر قسماً."), TEXT("Elige una sección."), TEXT("Choisissez une section."), TEXT("Wähle einen Bereich."), TEXT("Bir bölüm seçin."), TEXT("Escolha uma seção."), TEXT("Scegli una sezione."), TEXT("Выберите раздел."), TEXT("項目を選択してください。"), TEXT("请选择一个栏目。"), TEXT("항목을 선택하세요."))},
            {TEXT("ashen_march"), MakeRow(TEXT("ASHEN MARCH"), TEXT("مسير الرماد"), TEXT("MARCHA CENICIENTA"), TEXT("MARCHE DES CENDRES"), TEXT("ASCHENMARSCH"), TEXT("KÜL YÜRÜYÜŞÜ"), TEXT("MARCHA DAS CINZAS"), TEXT("MARCIA DELLA CENERE"), TEXT("ПЕПЕЛЬНЫЙ МАРШ"), TEXT("灰の行軍"), TEXT("灰烬行军"), TEXT("잿빛 행군"))},
            {TEXT("field_survey"), MakeRow(TEXT("FIELD SURVEY"), TEXT("استكشاف المنطقة"), TEXT("EXPLORACIÓN"), TEXT("EXPLORATION"), TEXT("GELÄNDEKARTE"), TEXT("ARAZİ KEŞFİ"), TEXT("EXPLORAÇÃO"), TEXT("ESPLORAZIONE"), TEXT("РАЗВЕДКА"), TEXT("フィールド調査"), TEXT("区域勘察"), TEXT("현장 조사"))},
            {TEXT("phase"), MakeRow(TEXT("PHASE"), TEXT("المرحلة"), TEXT("FASE"), TEXT("PHASE"), TEXT("PHASE"), TEXT("AŞAMA"), TEXT("FASE"), TEXT("FASE"), TEXT("ФАЗА"), TEXT("フェーズ"), TEXT("阶段"), TEXT("페이즈"))},
            {TEXT("graphics_quality"), MakeRow(TEXT("GRAPHICS QUALITY"), TEXT("جودة الرسومات"), TEXT("CALIDAD GRÁFICA"), TEXT("QUALITÉ GRAPHIQUE"), TEXT("GRAFIKQUALITÄT"), TEXT("GRAFİK KALİTESİ"), TEXT("QUALIDADE GRÁFICA"), TEXT("QUALITÀ GRAFICA"), TEXT("КАЧЕСТВО ГРАФИКИ"), TEXT("画質"), TEXT("画质"), TEXT("그래픽 품질"))},
            {TEXT("low"), MakeRow(TEXT("LOW"), TEXT("منخفض"), TEXT("BAJO"), TEXT("FAIBLE"), TEXT("NIEDRIG"), TEXT("DÜŞÜK"), TEXT("BAIXO"), TEXT("BASSO"), TEXT("НИЗКОЕ"), TEXT("低"), TEXT("低"), TEXT("낮음"))},
            {TEXT("medium"), MakeRow(TEXT("MEDIUM"), TEXT("متوسط"), TEXT("MEDIO"), TEXT("MOYEN"), TEXT("MITTEL"), TEXT("ORTA"), TEXT("MÉDIO"), TEXT("MEDIO"), TEXT("СРЕДНЕЕ"), TEXT("中"), TEXT("中"), TEXT("중간"))},
            {TEXT("high"), MakeRow(TEXT("HIGH"), TEXT("عالٍ"), TEXT("ALTO"), TEXT("ÉLEVÉ"), TEXT("HOCH"), TEXT("YÜKSEK"), TEXT("ALTO"), TEXT("ALTO"), TEXT("ВЫСОКОЕ"), TEXT("高"), TEXT("高"), TEXT("높음"))},
            {TEXT("epic"), MakeRow(TEXT("EPIC"), TEXT("فائق"), TEXT("ÉPICO"), TEXT("ÉPIQUE"), TEXT("EPISCH"), TEXT("DESTANSI"), TEXT("ÉPICO"), TEXT("EPICO"), TEXT("ЭПИЧЕСКОЕ"), TEXT("最高"), TEXT("史诗"), TEXT("에픽"))},
            {TEXT("camera_sensitivity"), MakeRow(TEXT("CAMERA SENSITIVITY"), TEXT("حساسية الكاميرا"), TEXT("SENSIBILIDAD DE CÁMARA"), TEXT("SENSIBILITÉ DE LA CAMÉRA"), TEXT("KAMERASEMPFINDLICHKEIT"), TEXT("KAMERA HASSASİYETİ"), TEXT("SENSIBILIDADE DA CÂMERA"), TEXT("SENSIBILITÀ TELECAMERA"), TEXT("ЧУВСТВИТЕЛЬНОСТЬ КАМЕРЫ"), TEXT("カメラ感度"), TEXT("镜头灵敏度"), TEXT("카메라 감도"))},
            {TEXT("location"), MakeRow(TEXT("LOCATION"), TEXT("موقع"), TEXT("UBICACIÓN"), TEXT("LIEU"), TEXT("ORT"), TEXT("KONUM"), TEXT("LOCAL"), TEXT("POSIZIONE"), TEXT("МЕСТО"), TEXT("場所"), TEXT("地点"), TEXT("위치"))},
            {TEXT("region"), MakeRow(TEXT("REGION"), TEXT("منطقة"), TEXT("REGIÓN"), TEXT("RÉGION"), TEXT("REGION"), TEXT("BÖLGE"), TEXT("REGIÃO"), TEXT("REGIONE"), TEXT("ОБЛАСТЬ"), TEXT("地域"), TEXT("区域"), TEXT("지역"))},
            {TEXT("landmark"), MakeRow(TEXT("LANDMARK"), TEXT("معلم"), TEXT("HITO"), TEXT("REPÈRE"), TEXT("WAHRZEICHEN"), TEXT("YAPI"), TEXT("MARCO"), TEXT("PUNTO DI RIFERIMENTO"), TEXT("ОРИЕНТИР"), TEXT("目印"), TEXT("地标"), TEXT("랜드마크"))},
            {TEXT("rest_point"), MakeRow(TEXT("REST POINT"), TEXT("نقطة استراحة"), TEXT("PUNTO DE DESCANSO"), TEXT("POINT DE REPOS"), TEXT("RASTPLATZ"), TEXT("DİNLENME NOKTASI"), TEXT("PONTO DE DESCANSO"), TEXT("PUNTO DI RIPOSO"), TEXT("ТОЧКА ОТДЫХА"), TEXT("休息地点"), TEXT("休息点"), TEXT("휴식 지점"))},
            {TEXT("boss"), MakeRow(TEXT("BOSS"), TEXT("زعيم"), TEXT("JEFE"), TEXT("BOSS"), TEXT("BOSS"), TEXT("BOSS"), TEXT("CHEFE"), TEXT("BOSS"), TEXT("БОСС"), TEXT("ボス"), TEXT("首领"), TEXT("보스"))},
            {TEXT("gate"), MakeRow(TEXT("GATE"), TEXT("بوابة"), TEXT("PUERTA"), TEXT("PORTE"), TEXT("TOR"), TEXT("KAPI"), TEXT("PORTÃO"), TEXT("PORTA"), TEXT("ВОРОТА"), TEXT("門"), TEXT("大门"), TEXT("관문"))},
            {TEXT("shortcut"), MakeRow(TEXT("SHORTCUT"), TEXT("طريق مختصر"), TEXT("ATAJO"), TEXT("RACCOURCI"), TEXT("ABKÜRZUNG"), TEXT("KISAYOL"), TEXT("ATALHO"), TEXT("SCORCIATOIA"), TEXT("СОКРАЩЕНИЕ"), TEXT("近道"), TEXT("捷径"), TEXT("지름길"))},
            {TEXT("settings_pending"), MakeRow(TEXT("Audio and advanced touch settings are still in development."), TEXT("إعدادات الصوت والتحكم المتقدم باللمس قيد التطوير."), TEXT("Los ajustes de audio y controles táctiles avanzados están en desarrollo."), TEXT("Les réglages audio et tactiles avancés sont en développement."), TEXT("Audio- und erweiterte Touch-Einstellungen sind in Entwicklung."), TEXT("Ses ve gelişmiş dokunmatik ayarları geliştiriliyor."), TEXT("As opções de áudio e controles táteis avançados estão em desenvolvimento."), TEXT("Le impostazioni audio e touch avanzate sono in sviluppo."), TEXT("Настройки звука и расширенного сенсорного управления в разработке."), TEXT("音声と高度なタッチ操作の設定は開発中です。"), TEXT("音频和高级触控设置仍在开发中。"), TEXT("오디오 및 고급 터치 설정은 개발 중입니다."))},
            {TEXT("inventory_title"), MakeRow(TEXT("INVENTORY"), TEXT("الحقيبة"), TEXT("INVENTARIO"), TEXT("INVENTAIRE"), TEXT("INVENTAR"), TEXT("ENVANTER"), TEXT("INVENTÁRIO"), TEXT("INVENTARIO"), TEXT("ИНВЕНТАРЬ"), TEXT("所持品"), TEXT("物品栏"), TEXT("인벤토리"))},
            {TEXT("rarity"), MakeRow(TEXT("RARITY"), TEXT("الندرة"), TEXT("RAREZA"), TEXT("RARETÉ"), TEXT("SELTENHEIT"), TEXT("NADİRLİK"), TEXT("RARIDADE"), TEXT("RARITÀ"), TEXT("РЕДКОСТЬ"), TEXT("レア度"), TEXT("稀有度"), TEXT("희귀도"))},
            {TEXT("weight"), MakeRow(TEXT("WEIGHT"), TEXT("الوزن"), TEXT("PESO"), TEXT("POIDS"), TEXT("GEWICHT"), TEXT("AĞIRLIK"), TEXT("PESO"), TEXT("PESO"), TEXT("ВЕС"), TEXT("重量"), TEXT("重量"), TEXT("무게"))},
            {TEXT("weapon"), MakeRow(TEXT("WEAPON"), TEXT("السلاح"), TEXT("ARMA"), TEXT("ARME"), TEXT("WAFFE"), TEXT("SİLAH"), TEXT("ARMA"), TEXT("ARMA"), TEXT("ОРУЖИЕ"), TEXT("武器"), TEXT("武器"), TEXT("무기"))},
            {TEXT("armor"), MakeRow(TEXT("ARMOR"), TEXT("الدرع"), TEXT("ARMADURA"), TEXT("ARMURE"), TEXT("RÜSTUNG"), TEXT("ZIRH"), TEXT("ARMADURA"), TEXT("ARMATURA"), TEXT("БРОНЯ"), TEXT("防具"), TEXT("护甲"), TEXT("방어구"))},
            {TEXT("relic"), MakeRow(TEXT("RELIC"), TEXT("الأثر"), TEXT("RELIQUIA"), TEXT("RELIQUE"), TEXT("RELIKT"), TEXT("KALINTI"), TEXT("RELÍQUIA"), TEXT("RELIQUIA"), TEXT("РЕЛИКВИЯ"), TEXT("遺物"), TEXT("遗物"), TEXT("유물"))},
            {TEXT("attack_bonus"), MakeRow(TEXT("ATTACK BONUS"), TEXT("زيادة الهجوم"), TEXT("BONO DE ATAQUE"), TEXT("BONUS D'ATTAQUE"), TEXT("ANGRIFFSBONUS"), TEXT("SALDIRI BONUSU"), TEXT("BÔNUS DE ATAQUE"), TEXT("BONUS ATTACCO"), TEXT("БОНУС АТАКИ"), TEXT("攻撃ボーナス"), TEXT("攻击加成"), TEXT("공격 보너스"))},
            {TEXT("defense"), MakeRow(TEXT("DEFENSE"), TEXT("الدفاع"), TEXT("DEFENSA"), TEXT("DÉFENSE"), TEXT("VERTEIDIGUNG"), TEXT("SAVUNMA"), TEXT("DEFESA"), TEXT("DIFESA"), TEXT("ЗАЩИТА"), TEXT("防御"), TEXT("防御"), TEXT("방어"))},
            {TEXT("carried_weight"), MakeRow(TEXT("CARRIED WEIGHT"), TEXT("الوزن المحمول"), TEXT("PESO TRANSPORTADO"), TEXT("POIDS PORTÉ"), TEXT("TRAGLAST"), TEXT("TAŞINAN AĞIRLIK"), TEXT("PESO CARREGADO"), TEXT("PESO TRASPORTATO"), TEXT("ПЕРЕНОСИМЫЙ ВЕС"), TEXT("所持重量"), TEXT("携带重量"), TEXT("소지 무게"))},
            {TEXT("none"), MakeRow(TEXT("None"), TEXT("لا يوجد"), TEXT("Ninguno"), TEXT("Aucun"), TEXT("Keine"), TEXT("Yok"), TEXT("Nenhum"), TEXT("Nessuno"), TEXT("Нет"), TEXT("なし"), TEXT("无"), TEXT("없음"))},
            {TEXT("level"), MakeRow(TEXT("LEVEL"), TEXT("المستوى"), TEXT("NIVEL"), TEXT("NIVEAU"), TEXT("STUFE"), TEXT("SEVİYE"), TEXT("NÍVEL"), TEXT("LIVELLO"), TEXT("УРОВЕНЬ"), TEXT("レベル"), TEXT("等级"), TEXT("레벨"))},
            {TEXT("experience"), MakeRow(TEXT("EXPERIENCE"), TEXT("الخبرة"), TEXT("EXPERIENCIA"), TEXT("EXPÉRIENCE"), TEXT("ERFAHRUNG"), TEXT("DENEYİM"), TEXT("EXPERIÊNCIA"), TEXT("ESPERIENZA"), TEXT("ОПЫТ"), TEXT("経験値"), TEXT("经验"), TEXT("경험치"))},
            {TEXT("echoes"), MakeRow(TEXT("ECHOES"), TEXT("الأصداء"), TEXT("ECOS"), TEXT("ÉCHOS"), TEXT("ECHOS"), TEXT("YANKILAR"), TEXT("ECOS"), TEXT("ECHI"), TEXT("ОТЗВУКИ"), TEXT("残響"), TEXT("回响"), TEXT("메아리"))},
            {TEXT("attack"), MakeRow(TEXT("ATTACK"), TEXT("الهجوم"), TEXT("ATAQUE"), TEXT("ATTAQUE"), TEXT("ANGRIFF"), TEXT("SALDIRI"), TEXT("ATAQUE"), TEXT("ATTACCO"), TEXT("АТАКА"), TEXT("攻撃"), TEXT("攻击"), TEXT("공격"))}
        };
        return Table;
    }
}

float UEclipseLocalizationLibrary::GetLookSensitivity()
{
    if (GCachedLookSensitivity < 0.0f)
    {
        const UEclipseSaveGame* Save = LoadLocalizationSave();
        GCachedLookSensitivity = Save ? FMath::Clamp(Save->SavedLookSensitivity, 0.5f, 2.0f) : 1.0f;
    }
    return GCachedLookSensitivity;
}

bool UEclipseLocalizationLibrary::SetLookSensitivity(float Sensitivity)
{
    UEclipseSaveGame* Save = LoadLocalizationSave();
    if (!Save) Save = Cast<UEclipseSaveGame>(UGameplayStatics::CreateSaveGameObject(UEclipseSaveGame::StaticClass()));
    if (!Save) return false;
    Save->SavedLookSensitivity = FMath::Clamp(Sensitivity, 0.5f, 2.0f);
    const bool bSaved = UGameplayStatics::SaveGameToSlot(Save, TEXT("EclipseSaveSlot"), 0);
    if (bSaved) GCachedLookSensitivity = Save->SavedLookSensitivity;
    return bSaved;
}

FName UEclipseLocalizationLibrary::GetLanguageCode()
{
    if (!bLanguageCacheInitialized)
    {
        const UEclipseSaveGame* Save = LoadLocalizationSave();
        GCachedLanguageCode = Save && SupportedLanguages().Contains(Save->SavedLanguageCode)
            ? Save->SavedLanguageCode : FName(TEXT("en"));
        bLanguageCacheInitialized = true;
    }
    return GCachedLanguageCode;
}

bool UEclipseLocalizationLibrary::SetLanguageCode(FName LanguageCode)
{
    if (!SupportedLanguages().Contains(LanguageCode)) return false;
    UEclipseSaveGame* Save = LoadLocalizationSave();
    if (!Save) Save = Cast<UEclipseSaveGame>(UGameplayStatics::CreateSaveGameObject(UEclipseSaveGame::StaticClass()));
    if (!Save) return false;
    Save->SavedLanguageCode = LanguageCode;
    const bool bSaved = UGameplayStatics::SaveGameToSlot(Save, TEXT("EclipseSaveSlot"), 0);
    if (bSaved)
    {
        GCachedLanguageCode = LanguageCode;
        bLanguageCacheInitialized = true;
    }
    return bSaved;
}

TArray<FName> UEclipseLocalizationLibrary::GetSupportedLanguageCodes()
{
    return SupportedLanguages();
}

FText UEclipseLocalizationLibrary::GetLanguageDisplayName(FName LanguageCode)
{
    const auto* Row = TranslationTable().Find(TEXT("language_name"));
    return FText::FromString(Row ? Row->FindRef(LanguageCode) : FString(TEXT("English")));
}

FText UEclipseLocalizationLibrary::Localize(FName Key)
{
    const FName Language = GetLanguageCode();
    const auto* Row = TranslationTable().Find(Key);
    if (!Row) return FText::FromName(Key);
    const FString* Value = Row->Find(Language);
    if (!Value) Value = Row->Find(TEXT("en"));
    return FText::FromString(Value ? *Value : Key.ToString());
}
