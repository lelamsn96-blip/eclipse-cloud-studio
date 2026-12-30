#include "EclipseMerchant.h"

#include "Components/SceneComponent.h"

AEclipseMerchant::AEclipseMerchant()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    FEclipseMerchantOffer BasicFlask;
    BasicFlask.Item.ItemId = TEXT("merchant_flask");
    BasicFlask.Item.DisplayName = FText::FromString(TEXT("Wayfarer's Flask"));
    BasicFlask.Item.Description = FText::FromString(TEXT("A small restorative draught sold by travelling merchants."));
    BasicFlask.Item.Category = TEXT("Consumable");
    BasicFlask.Item.Quantity = 1;
    BasicFlask.Item.HealAmount = 45.0f;
    BasicFlask.Item.Weight = 0.4f;
    BasicFlask.Price = 40;
    BasicFlask.Stock = 8;
    Offers.Add(BasicFlask);

    FEclipseMerchantOffer FieldBlade;
    FieldBlade.Item.ItemId = TEXT("merchant_field_blade");
    FieldBlade.Item.DisplayName = FText::FromString(TEXT("Field-forged Blade"));
    FieldBlade.Item.Description = FText::FromString(TEXT("A practical weapon made for long journeys."));
    FieldBlade.Item.Category = TEXT("Weapon");
    FieldBlade.Item.AttackBonus = 11;
    FieldBlade.Item.Rarity = EEclipseItemRarity::Uncommon;
    FieldBlade.Item.Weight = 4.0f;
    FieldBlade.Price = 180;
    FieldBlade.Stock = 2;
    Offers.Add(FieldBlade);
}

bool AEclipseMerchant::PurchaseItem(AEclipseCharacter* Buyer, FName ItemId)
{
    if (!IsValid(Buyer) || ItemId.IsNone()) return false;
    if (FVector::DistSquared(Buyer->GetActorLocation(), GetActorLocation()) > FMath::Square(InteractionRange)) return false;

    FEclipseMerchantOffer* Offer = Offers.FindByPredicate([ItemId](const FEclipseMerchantOffer& Entry)
    {
        return Entry.Item.ItemId == ItemId;
    });

    if (!Offer || Offer->Price < 0 || Offer->Item.Quantity <= 0 || (Offer->Stock == 0) || Offer->Stock < -1)
        return false;

    if (!Buyer->TrySpendEchoes(Offer->Price)) return false;

    if (!Buyer->AddInventoryItem(Offer->Item))
    {
        Buyer->AddEchoes(Offer->Price);
        return false;
    }

    if (Offer->Stock > 0) --Offer->Stock;
    return true;
}

bool AEclipseMerchant::SellItem(AEclipseCharacter* Seller, FName ItemId, int32 Quantity, int32 UnitPrice)
{
    if (!IsValid(Seller) || ItemId.IsNone() || Quantity <= 0 || UnitPrice < 0) return false;
    if (FVector::DistSquared(Seller->GetActorLocation(), GetActorLocation()) > FMath::Square(InteractionRange)) return false;
    if (!Seller->RemoveInventoryItem(ItemId, Quantity)) return false;
    const int64 TotalValue = static_cast<int64>(Quantity) * static_cast<int64>(UnitPrice);
    Seller->AddEchoes(static_cast<int32>(FMath::Clamp<int64>(TotalValue, 0, MAX_int32)));
    return true;
}

FString AEclipseMerchant::GetOfferList() const
{
    FString Result = TEXT("MERCHANT\n");
    for (const FEclipseMerchantOffer& Offer : Offers)
    {
        const FString StockText = Offer.Stock < 0 ? TEXT("UNLIMITED") : FString::FromInt(Offer.Stock);
        Result += FString::Printf(TEXT("%s | %d ECHOES | STOCK: %s\n"),
            *Offer.Item.DisplayName.ToString(), Offer.Price, *StockText);
    }
    return Result;
}
