#include "EclipseEnemyBase.h"

#include "EclipseCharacter.h"
#include "EclipseItemPickup.h"
#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

AEclipseEnemyBase::AEclipseEnemyBase()
{
    PrimaryActorTick.bCanEverTick = true;
    Tags.AddUnique(FName("Enemy"));
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->MaxWalkSpeed = 265.0f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
}

void AEclipseEnemyBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (CurrentHealth <= 0.0f) return;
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
        UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this, UDamageType::StaticClass());
    }
}

float AEclipseEnemyBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (CurrentHealth <= 0.0f) return 0.0f;
    const float AppliedDamage = FMath::Clamp(DamageAmount, 0.0f, CurrentHealth);
    CurrentHealth -= AppliedDamage;
    if (CurrentHealth <= 0.0f)
    {
        CurrentHealth = 0.0f;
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
