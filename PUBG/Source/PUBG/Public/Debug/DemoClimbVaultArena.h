// 攀爬/翻越演示用白膜场地：5 个攀爬高度档 + 5 个翻越高度档

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DemoClimbVaultArena.generated.h"

class UStaticMeshComponent;
class UTextRenderComponent;

UCLASS(Blueprintable)
class PUBG_API ADemoClimbVaultArena : public AActor
{
	GENERATED_BODY()

public:
	ADemoClimbVaultArena();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<USceneComponent> Root;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Boxes;

	UPROPERTY()
	TArray<TObjectPtr<UTextRenderComponent>> Labels;

	UStaticMeshComponent* MakeBox(const FName& Name, const FVector& Location, const FVector& SizeCm);
	void MakeLabel(const FName& Name, const FVector& Location, const FString& Text, float FacingYaw);
	void MakeWindow(const FName& Prefix, const FVector& Center);
};
