// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CharacterPreview.generated.h"

class UPointLightComponent;
class USkeletalMeshComponent;
class USkeletalMesh;
class UStaticMesh;
class UStaticMeshComponent;
class USceneCaptureComponent2D;
class USceneComponent;
class USpotLightComponent;
class UTextureRenderTarget2D;

USTRUCT(BlueprintType)
struct FCharacterPreviewAttachment
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMesh> Mesh = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName SocketName = NAME_None;
};

USTRUCT(BlueprintType)
struct FCharacterPreviewMount
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USkeletalMesh> Mesh = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName SocketName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FCharacterPreviewAttachment> Attachments;
};

UCLASS()
class PUBG_API ACharacterPreview : public AActor
{
	GENERATED_BODY()

public:
	ACharacterPreview();

protected:
	virtual void BeginPlay() override;

public:
	void SetRenderTarget(UTextureRenderTarget2D* NewTarget);

	void SetPreviewMesh(USkeletalMesh* NewMesh);

	void ApplyMounts(const TArray<FCharacterPreviewMount>& Mounts);

	void RefreshPreview();

	void SetPreviewYaw(float NewYaw);

	void AddPreviewYaw(float DeltaYaw);

	FORCEINLINE float GetPreviewYaw() const { return PreviewYaw; }

	void SetCaptureEveryFrame(bool bEnable);

	bool HasSocket(FName SocketName) const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Preview")
	TObjectPtr<USkeletalMeshComponent> CharacterMeshComp;

	UPROPERTY(EditDefaultsOnly, Category = "Preview")
	FName Primary1SocketName = TEXT("Primary1_Socket");

	UPROPERTY(EditDefaultsOnly, Category = "Preview")
	FName Primary2SocketName = TEXT("Primary2_Socket");

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> RootSceneComp;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneCaptureComponent2D> SceneCaptureComp;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpotLightComponent> KeyLight;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPointLightComponent> FillLight;

	UPROPERTY()
	TArray<TObjectPtr<USkeletalMeshComponent>> MountComponents;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> AttachmentComponents;

	float PreviewYaw = 0.f;

	float PreviewBaseYaw = 0.f;

	bool bPreviewYawCached = false;
};
