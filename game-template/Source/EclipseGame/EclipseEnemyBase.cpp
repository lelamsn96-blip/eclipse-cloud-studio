#include "EclipseEnemyBase.h"

#include "EclipseCharacter.h"
#include "EclipseItemPickup.h"
#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AEclipseEnemyBase::AEclipseEnemyBase()
{
    PrimaryActorTick.bCanEverTick = true;
    Tags.AddUnique(FName("Enemy"));
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->MaxWalkSpeed = 265.0f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    CurrentPoise = MaxPoise;
}

void AEclipseEnemyBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (CurrentHealth <= 0.0f) return;
    if (PoiseRecoveryDelay > 0.0f) PoiseRecoveryDelay = FMath::Max(0.0f, PoiseRecoveryDelay - DeltaSeconds);
    else if (!bIsStaggered && CurrentPoise < MaxPoise) CurrentPoise = FMath::Min(MaxPoise, CurrentPoise + PoiseRecoveryPerSecond * DeltaSeconds);
    if (bIsStaggered) return;
    AttackTimer = FMath::Max(0.0f, AttackTimer - DeltaSeconds);
    AEclipseCharacter* Player = Cast<AEclipseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!Player || Player->GetHealthPercent() <= 0.0f) return;
    const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
    const float Distance = ToPlayer.Size();
    if (Distance > DetectionRange) return;
    if (Distance > AttackRange)
    {
        AddMovementInput(ToPlayer.GetSafeNormal(), 1.0f);
        return;
    }
    SetActorRotation(FRotator(0.0f, ToPlayer.Rotation().Yaw, 0.0f));
    if (AttackTimer <= 0.0f)
    {
        AttackTimer = AttackInterval;
        PerformEnemyAttack(Player);
    }
}

void AEclipseEnemyBase::PerformEnemyAttack(AEclipseCharacter* Player)
{
    if (Player) UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this, UDamageType::StaticClass());
}

void AEclipseEnemyBase::ApplyPoiseDamage(float Amount)
{
    if (CurrentHealth <= 0.0f || bIsStaggered || Amount <= 0.0f) return;
    CurrentPoise = FMath::Max(0.0f, CurrentPoise - Amount);
    PoiseRecoveryDelay = 3.0f;
    if (CurrentPoise <= 0.0f)
    {
        bIsStaggered = true;
        AttackTimer = FMath::Max(AttackTimer, StaggerDuration);
        GetCharacterMovement()->StopMovementImmediately();
        GetCharacterMovement()->DisableMovement();
        GetWorldTimerManager().SetTimer(StaggerTimerHandle, this, &AEclipseEnemyBase::EndStagger, StaggerDuration, false);
    }
}

void AEclipseEnemyBase::EndStagger()
{
    if (CurrentHealth <= 0.0f) return;
    bIsStaggered = false;
    CurrentPoise = MaxPoise;
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);
}

float AEclipseEnemyBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (CurrentHealth <= 0.0f) return 0.0f;
    const float AppliedDamage = FMath::Clamp(DamageAmount, 0.0f, CurrentHealth);
    CurrentHealth -= AppliedDamage;
    if (CurrentHealth <= 0.0f)
    {
        CurrentHealth = 0.0f;
        GetWorldTimerManager().ClearTimer(StaggerTimerHandle);
        GetCharacterMovement()->DisableMovement();
        SetActorEnableCollision(false);
        if (AEclipseCharacter* Player = Cast<AEclipseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0))) Player->AddExperience(35);
        if (LootPickupClass && !LootItem.ItemId.IsNone() && FMath::FRand() <= LootDropChance)
        {
            const FVector DropLocation = GetActorLocation() + FVector(0.0f, 0.0f, 35.0f);
            AEclipseItemPickup* Pickup = GetWorld()->SpawnActor<AEclipseItemPickup>(LootPickupClass, DropLocation, FRotator::ZeroRotator);
            if (Pickup) Pickup->InitializePickup(LootItem);
        }
        SetLifeSpan(2.5f);
    }
    return AppliedDamage;
}
