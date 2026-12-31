#include "EclipseLocalizationLibrary.h"
#include "EclipseSaveGame.h"
#include "Kismet/GameplayStatics.h"

namespace
{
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
            {TEXT("language_name"), MakeRow(TEXT("English"), TEXT("العربية"), TEXT("Español"), TEXT("Français"), TEXT("Deutsch"), TEXT("Türkçe"), TEXT("Português"), TEXT("Italiano"), TEXT("Русский"), TEXT("日本語"), TEXT("简体中文"), TEXT("한국어"))}
        };
        return Table;
    }
}

FName UEclipseLocalizationLibrary::GetLanguageCode()
{
    if (const UEclipseSaveGame* Save = LoadLocalizationSave())
        if (SupportedLanguages().Contains(Save->SavedLanguageCode)) return Save->SavedLanguageCode;
    return TEXT("en");
}

bool UEclipseLocalizationLibrary::SetLanguageCode(FName LanguageCode)
{
    if (!SupportedLanguages().Contains(LanguageCode)) return false;
    UEclipseSaveGame* Save = LoadLocalizationSave();
    if (!Save) Save = Cast<UEclipseSaveGame>(UGameplayStatics::CreateSaveGameObject(UEclipseSaveGame::StaticClass()));
    if (!Save) return false;
    Save->SavedLanguageCode = LanguageCode;
    return UGameplayStatics::SaveGameToSlot(Save, TEXT("EclipseSaveSlot"), 0);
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
