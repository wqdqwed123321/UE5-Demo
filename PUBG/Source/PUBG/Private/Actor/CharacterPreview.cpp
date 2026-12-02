// Fill out your copyright notice in the Description page of Project Settings.

#include "Actor/CharacterPreview.h"

#include "Components/PointLightComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/SpotLightComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"

ACharacterPreview::ACharacterPreview()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = false;

	RootSceneComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComp"));
	RootComponent = RootSceneComp;

	CharacterMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("CharacterMeshComp"));
	CharacterMeshComp->SetupAttachment(RootComponent);
	CharacterMeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	CharacterMeshComp->SetCastShadow(false);
	CharacterMeshComp->SetRelativeLocation(FVector(0.f, 0.f, -90.f));

	SceneCaptureComp = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCaptureComp"));
	SceneCaptureComp->SetupAttachment(RootComponent);
	SceneCaptureComp->SetRelativeLocation(FVector(320.f, 0.f, 90.f));
	SceneCaptureComp->SetRelativeRotation(FRotator(0.f, 180.f, 0.f));
	SceneCaptureComp->FOVAngle = 40.f;
	SceneCaptureComp->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
	SceneCaptureComp->bCaptureEveryFrame = false;
	SceneCaptureComp->bCaptureOnMovement = false;
	SceneCaptureComp->ShowFlags.SetAtmosphere(false);
	SceneCaptureComp->ShowFlags.SetFog(false);
	SceneCaptureComp->ShowFlags.SetVolumetricFog(false);
	SceneCaptureComp->ShowFlags.SetSkyLighting(false);
	SceneCaptureComp->ShowFlags.SetMotionBlur(false);
	SceneCaptureComp->ShowFlags.SetEyeAdaptation(false);

	KeyLight = CreateDefaultSubobject<USpotLightComponent>(TEXT("KeyLight"));
	KeyLight->SetupAttachment(RootComponent);
	KeyLight->SetRelativeLocation(FVector(180.f, -140.f, 200.f));
	KeyLight->SetRelativeRotation(FRotator(-40.f, -150.f, 0.f));
	KeyLight->SetIntensity(8000.f);
	KeyLight->InnerConeAngle = 15.f;
	KeyLight->OuterConeAngle = 45.f;
	KeyLight->AttenuationRadius = 1200.f;

	FillLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("FillLight"));
	FillLight->SetupAttachment(RootComponent);
	FillLight->SetRelativeLocation(FVector(150.f, 160.f, 120.f));
	FillLight->SetIntensity(3000.f);
	FillLight->AttenuationRadius = 1000.f;
}

void ACharacterPreview::BeginPlay()
{
	Super::BeginPlay();

	if (SceneCaptureComp)
	{
		SceneCaptureComp->ShowOnlyActors.Add(this);
	}
}

void ACharacterPreview::SetRenderTarget(UTextureRenderTarget2D* NewTarget)
{
	if (SceneCaptureComp && NewTarget)
	{
		SceneCaptureComp->TextureTarget = NewTarget;
	}
}

void ACharacterPreview::SetPreviewMesh(USkeletalMesh* NewMesh)
{
	if (!CharacterMeshComp) return;

	CharacterMeshComp->SetVisibility(true, true);
	CharacterMeshComp->SetHiddenInGame(false);
	CharacterMeshComp->SetOwnerNoSee(false);
	CharacterMeshComp->SetOnlyOwnerSee(false);
	CharacterMeshComp->bRenderInMainPass = true;
	CharacterMeshComp->bRenderInDepthPass = true;
	CharacterMeshComp->MarkRenderStateDirty();

	if (!NewMesh)
	{
		UE_LOG(LogTemp, Warning, TEXT("CharacterPreview: body mesh is null, keep BP default mesh"));
		return;
	}

	CharacterMeshComp->SetSkeletalMesh(NewMesh);
	UE_LOG(LogTemp, Log, TEXT("CharacterPreview: body mesh = %s"), *NewMesh->GetPathName());
}

void ACharacterPreview::ApplyMounts(const TArray<FCharacterPreviewMount>& Mounts)
{
	if (!CharacterMeshComp) return;

	for (USkeletalMeshComponent* OldComp : MountComponents)
	{
		if (IsValid(OldComp))
		{
			if (SceneCaptureComp)
			{
				SceneCaptureComp->ShowOnlyComponents.Remove(OldComp);
			}
			OldComp->DestroyComponent();
		}
	}
	MountComponents.Empty();

	for (UStaticMeshComponent* OldAttach : AttachmentComponents)
	{
		if (IsValid(OldAttach))
		{
			if (SceneCaptureComp)
			{
				SceneCaptureComp->ShowOnlyComponents.Remove(OldAttach);
			}
			OldAttach->DestroyComponent();
		}
	}
	AttachmentComponents.Empty();

	for (const FCharacterPreviewMount& Entry : Mounts)
	{
		if (!Entry.Mesh) continue;

		FName SocketName = Entry.SocketName;
		if (SocketName == NAME_None || !CharacterMeshComp->DoesSocketExist(SocketName)) continue;

		USkeletalMeshComponent* NewComp = NewObject<USkeletalMeshComponent>(this);
		if (!NewComp) continue;

		NewComp->RegisterComponent();
		NewComp->SetSkeletalMesh(Entry.Mesh);
		NewComp->AttachToComponent(CharacterMeshComp, FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);
		NewComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		NewComp->SetCastShadow(false);
		NewComp->SetVisibility(true);

		MountComponents.Add(NewComp);

		if (SceneCaptureComp)
		{
			SceneCaptureComp->ShowOnlyComponents.Add(NewComp);
		}

		for (const FCharacterPreviewAttachment& AttachEntry : Entry.Attachments)
		{
			if (!AttachEntry.Mesh || AttachEntry.SocketName == NAME_None) continue;
			if (!NewComp->DoesSocketExist(AttachEntry.SocketName)) continue;

			UStaticMeshComponent* NewAttach = NewObject<UStaticMeshComponent>(this);
			if (!NewAttach) continue;

			NewAttach->RegisterComponent();
			NewAttach->SetStaticMesh(AttachEntry.Mesh);
			NewAttach->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			NewAttach->SetCastShadow(false);
			NewAttach->SetVisibility(true);
			NewAttach->AttachToComponent(NewComp, FAttachmentTransformRules::SnapToTargetNotIncludingScale, AttachEntry.SocketName);
			NewAttach->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator);

			AttachmentComponents.Add(NewAttach);

			if (SceneCaptureComp)
			{
				SceneCaptureComp->ShowOnlyComponents.Add(NewAttach);
			}
		}
	}
}

void ACharacterPreview::RefreshPreview()
{
	if (SceneCaptureComp && SceneCaptureComp->TextureTarget)
	{
		SceneCaptureComp->CaptureScene();
	}
}

void ACharacterPreview::SetPreviewYaw(float NewYaw)
{
	if (!CharacterMeshComp) return;

	if (!bPreviewYawCached)
	{
		PreviewBaseYaw = CharacterMeshComp->GetRelativeRotation().Yaw;
		bPreviewYawCached = true;
	}

	PreviewYaw = FMath::UnwindDegrees(NewYaw);

	FRotator NewRotation = CharacterMeshComp->GetRelativeRotation();
	NewRotation.Yaw = PreviewBaseYaw + PreviewYaw;
	CharacterMeshComp->SetRelativeRotation(NewRotation);
}

void ACharacterPreview::AddPreviewYaw(float DeltaYaw)
{
	if (FMath::IsNearlyZero(DeltaYaw)) return;

	SetPreviewYaw(PreviewYaw + DeltaYaw);
}

void ACharacterPreview::SetCaptureEveryFrame(bool bEnable)
{
	if (!SceneCaptureComp) return;

	SceneCaptureComp->bCaptureEveryFrame = bEnable;
	if (!bEnable)
	{
		RefreshPreview();
	}
}

bool ACharacterPreview::HasSocket(FName SocketName) const
{
	if (SocketName == NAME_None || !CharacterMeshComp) return false;
	return CharacterMeshComp->DoesSocketExist(SocketName);
}
