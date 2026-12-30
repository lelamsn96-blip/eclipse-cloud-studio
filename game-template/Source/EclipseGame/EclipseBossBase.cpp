#include "EclipseBossBase.h"

#include "EclipseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

AEclipseBossBase::AEclipseBossBase()
{
    MaxHealth = 1400.0f;
    CurrentHealth = MaxHealth;
    MaxPoise = 220.0f;
    CurrentPoise = MaxPoise;
    DetectionRange = 2600.0f;
    AttackRange = 220.0f;
    AttackDamage = 28.0f;
    AttackInterval = 2.1f;
    GetCharacterMovement()->MaxWalkSpeed = 300.0f;
    Tags.AddUnique(FName("Boss"));
}

void AEclipseBossBase::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = MaxHealth;
    CurrentPoise = MaxPoise;

    switch (BossArchetype)
    {
    case EEclipseBossArchetype::DreadKnight:
        if (BossTitle.IsEmpty()) BossTitle = FText::FromString(TEXT("The Hollow Marshal"));
        AttackRange = 235.0f; AttackInterval = 1.75f; AttackDamage = 32.0f; break;
    case EEclipseBossArchetype::AshenBeast:
        if (BossTitle.IsEmpty()) BossTitle = FText::FromString(TEXT("The Mire-Crowned Matriarch"));
        AttackRange = 205.0f; AttackInterval = 2.35f; AttackDamage = 42.0f; GetCharacterMovement()->MaxWalkSpeed = 385.0f; break;
    case EEclipseBossArchetype::GraveColossus:
        if (BossTitle.IsEmpty()) BossTitle = FText::FromString(TEXT("The Bell-Tower Colossus"));
        AttackRange = 290.0f; AttackInterval = 3.1f; AttackDamage = 68.0f; MaxHealth = 2100.0f; CurrentHealth = MaxHealth; MaxPoise = 360.0f; CurrentPoise = MaxPoise; GetCharacterMovement()->MaxWalkSpeed = 185.0f; break;
    case EEclipseBossArchetype::RiftOracle:
        if (BossTitle.IsEmpty()) BossTitle = FText::FromString(TEXT("The Veiled Star-Seer"));
        AttackRange = 900.0f; AttackInterval = 2.8f; AttackDamage = 34.0f; MaxHealth = 1250.0f; CurrentHealth = MaxHealth; GetCharacterMovement()->MaxWalkSpeed = 220.0f; break;
    case EEclipseBossArchetype::StormWyvern:
        if (BossTitle.IsEmpty()) BossTitle = FText::FromString(TEXT("The Tempest Wyrm"));
        AttackRange = 820.0f; AttackInterval = 2.5f; AttackDamage = 48.0f; MaxHealth = 1850.0f; CurrentHealth = MaxHealth; GetCharacterMovement()->MaxWalkSpeed = 340.0f; break;
    case EEclipseBossArchetype::EclipseSovereign:
        BossTitle = FText::FromString(TEXT("The Eclipse Sovereign"));
        bIsFinalBoss = true;
        AttackRange = 760.0f; AttackInterval = 2.2f; AttackDamage = 54.0f; MaxHealth = 3200.0f; CurrentHealth = MaxHealth; MaxPoise = 420.0f; CurrentPoise = MaxPoise; GetCharacterMovement()->MaxWalkSpeed = 330.0f; break;
    default: break;
    }
}

void AEclipseBossBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateBossPhase();
}

void AEclipseBossBase::UpdateBossPhase()
{
    if (CurrentHealth <= 0.0f || MaxHealth <= 0.0f) return;
    const float Ratio = CurrentHealth / MaxHealth;
    int32 NewPhase = 1;
    if (Ratio <= ThirdPhaseHealthRatio) NewPhase = 3;
    else if (Ratio <= SecondPhaseHealthRatio) NewPhase = 2;

    if (NewPhase > CurrentPhase)
    {
        CurrentPhase = NewPhase;
        if (CurrentPhase == 2)
        {
            AttackDamage *= PhaseTwoDamageMultiplier;
            AttackInterval *= 0.88f;
            GetCharacterMovement()->MaxWalkSpeed *= 1.12f;
        }
        else if (CurrentPhase == 3)
        {
            AttackDamage *= PhaseThreeDamageMultiplier / FMath::Max(1.0f, PhaseTwoDamageMultiplier);
            AttackInterval *= 0.78f;
            GetCharacterMovement()->MaxWalkSpeed *= 1.15f;
        }
        OnBossPhaseChanged(CurrentPhase);
    }
}

void AEclipseBossBase::PerformEnemyAttack(AEclipseCharacter* Player)
{
    if (!Player) return;
    const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
    const float Distance = ToPlayer.Size();
    const FVector Forward = GetActorForwardVector();
    const float Facing = FVector::DotProduct(Forward, ToPlayer.GetSafeNormal());

    switch (BossArchetype)
    {
    case EEclipseBossArchetype::DreadKnight:
        UGameplayStatics::ApplyDamage(Player, AttackDamage * 0.72f, GetController(), this, UDamageType::StaticClass());
        if (CurrentPhase >= 2) UGameplayStatics::ApplyDamage(Player, AttackDamage * 0.48f, GetController(), this, UDamageType::StaticClass());
        break;
    case EEclipseBossArchetype::AshenBeast:
        if (Distance > 120.0f) LaunchCharacter(ToPlayer.GetSafeNormal() * 470.0f + FVector(0.0f, 0.0f, 110.0f), true, true);
        UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this, UDamageType::StaticClass());
        break;
    case EEclipseBossArchetype::GraveColossus:
        UGameplayStatics::ApplyDamage(Player, AttackDamage * (CurrentPhase >= 2 ? 1.65f : 1.35f), GetController(), this, UDamageType::StaticClass());
        break;
    case EEclipseBossArchetype::RiftOracle:
        if (Distance <= 900.0f) UGameplayStatics::ApplyDamage(Player, AttackDamage * (CurrentPhase >= 2 ? 1.35f : 1.0f), GetController(), this, UDamageType::StaticClass());
        break;
    case EEclipseBossArchetype::StormWyvern:
        if (Facing > 0.15f && Distance <= 900.0f)
            UGameplayStatics::ApplyDamage(Player, AttackDamage * (CurrentPhase >= 2 ? 1.45f : 1.0f), GetController(), this, UDamageType::StaticClass());
        break;
    case EEclipseBossArchetype::EclipseSovereign:
        if (CurrentPhase == 1)
        {
            UGameplayStatics::ApplyDamage(Player, AttackDamage * 0.85f, GetController(), this, UDamageType::StaticClass());
            UGameplayStatics::ApplyDamage(Player, AttackDamage * 0.45f, GetController(), this, UDamageType::StaticClass());
        }
        else if (CurrentPhase == 2)
        {
            if (Distance <= 760.0f) UGameplayStatics::ApplyDamage(Player, AttackDamage * 1.35f, GetController(), this, UDamageType::StaticClass());
        }
        else
        {
            if (Distance <= 760.0f) UGameplayStatics::ApplyDamage(Player, AttackDamage * 1.65f, GetController(), this, UDamageType::StaticClass());
            if (Facing > 0.35f && Distance <= 980.0f) UGameplayStatics::ApplyDamage(Player, AttackDamage * 0.55f, GetController(), this, UDamageType::StaticClass());
        }
        break;
    default:
        UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this, UDamageType::StaticClass());
        break;
    }
}

float AEclipseBossBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    const float PreviousHealth = CurrentHealth;
    const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    if (PreviousHealth > 0.0f && CurrentHealth <= 0.0f)
    {
        if (AEclipseCharacter* Player = Cast<AEclipseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
        {
            Player->AddExperience(bIsFinalBoss ? 2500 : 500);
            Player->AddEchoes(bIsFinalBoss ? 5000 : 900);
        }
    }
    return Applied;
}
