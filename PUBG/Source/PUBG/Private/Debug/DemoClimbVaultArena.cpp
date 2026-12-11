// Fill out your copyright notice in the Description page of Project Settings.

#include "Debug/DemoClimbVaultArena.h"

#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

ADemoClimbVaultArena::ADemoClimbVaultArena()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Root->SetMobility(EComponentMobility::Movable);
	RootComponent = Root;


	const float TierHeights[] = { 60.f, 90.f, 120.f, 160.f, 200.f };

	for (int32 i = 0; i < 5; ++i)
	{
		const float H = TierHeights[i];
		const float X = -600.f + 300.f * i;

		MakeBox(*FString::Printf(TEXT("ClimbBox%d"), i), FVector(X, 700.f, H * 0.5f), FVector(200.f, 150.f, H));
		MakeLabel(*FString::Printf(TEXT("ClimbLabel%d"), i), FVector(X, 615.f, H + 40.f),
			FString::Printf(TEXT("CLIMB T%d %.0fcm"), i + 1, H), -90.f);

		MakeBox(*FString::Printf(TEXT("VaultBox%d"), i), FVector(X, -700.f, H * 0.5f), FVector(200.f, 40.f, H));
		MakeLabel(*FString::Printf(TEXT("VaultLabel%d"), i), FVector(X, -660.f, H + 40.f),
			FString::Printf(TEXT("VAULT T%d %.0fcm"), i + 1, H), 90.f);
	}

	MakeWindow(TEXT("Window"), FVector(900.f, 0.f, 0.f));
}

UStaticMeshComponent* ADemoClimbVaultArena::MakeBox(const FName& Name, const FVector& Location,
	const FVector& SizeCm)
{
	UStaticMeshComponent* Comp = CreateDefaultSubobject<UStaticMeshComponent>(Name);
	Comp->SetupAttachment(Root);
	Comp->SetCollisionProfileName(TEXT("BlockAll"));
	Comp->SetGenerateOverlapEvents(true);
	Comp->SetMobility(EComponentMobility::Movable);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BasicMat(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (CubeMesh.Succeeded())
	{
		Comp->SetStaticMesh(CubeMesh.Object);
	}
	if (BasicMat.Succeeded())
	{
		Comp->SetMaterial(0, BasicMat.Object);
	}

	Comp->SetRelativeLocation(Location);
	Comp->SetRelativeScale3D(FVector(SizeCm.X / 100.f, SizeCm.Y / 100.f, SizeCm.Z / 100.f));

	Boxes.Add(Comp);
	return Comp;
}

void ADemoClimbVaultArena::MakeLabel(const FName& Name, const FVector& Location, const FString& Text,
	float FacingYaw)
{
	UTextRenderComponent* Label = CreateDefaultSubobject<UTextRenderComponent>(Name);
	Label->SetupAttachment(Root);
	Label->SetText(FText::FromString(Text));
	Label->SetWorldSize(45.f);
	Label->SetTextRenderColor(FColor::White);
	Label->SetHorizontalAlignment(EHTA_Center);
	Label->SetRelativeLocation(Location);
	Label->SetRelativeRotation(FRotator(0.f, FacingYaw, 0.f));
	Labels.Add(Label);
}

void ADemoClimbVaultArena::MakeWindow(const FName& Prefix, const FVector& Center)
{
	const float Thickness = 20.f;
	const float Width = 200.f;
	const float SillHeight = 70.f;
	const float OpeningWidth = 100.f;
	const float OpeningHeight = 110.f;
	const float TotalHeight = 300.f;

	const float PillarWidth = (Width - OpeningWidth) * 0.5f;
	const float HeaderHeight = TotalHeight - SillHeight - OpeningHeight;

	MakeBox(*FString::Printf(TEXT("%sSill"), *Prefix.ToString()),
		Center + FVector(0.f, 0.f, SillHeight * 0.5f), FVector(Thickness, Width, SillHeight));

	MakeBox(*FString::Printf(TEXT("%sHeader"), *Prefix.ToString()),
		Center + FVector(0.f, 0.f, SillHeight + OpeningHeight + HeaderHeight * 0.5f),
		FVector(Thickness, Width, HeaderHeight));

	const float PillarCenterZ = SillHeight + OpeningHeight * 0.5f;
	const float PillarY = (OpeningWidth + PillarWidth) * 0.5f;
	MakeBox(*FString::Printf(TEXT("%sPillarL"), *Prefix.ToString()),
		Center + FVector(0.f, -PillarY, PillarCenterZ), FVector(Thickness, PillarWidth, OpeningHeight));
	MakeBox(*FString::Printf(TEXT("%sPillarR"), *Prefix.ToString()),
		Center + FVector(0.f, PillarY, PillarCenterZ), FVector(Thickness, PillarWidth, OpeningHeight));

	MakeLabel(*FString::Printf(TEXT("%sLabel"), *Prefix.ToString()),
		Center + FVector(0.f, 0.f, TotalHeight + 40.f),
		FString::Printf(TEXT("WINDOW sill %.0f open %.0fx%.0f"), SillHeight, OpeningWidth, OpeningHeight),
		0.f);
}

void ADemoClimbVaultArena::BeginPlay()
{
	Super::BeginPlay();

	for (UStaticMeshComponent* Box : Boxes)
	{
		if (!Box) continue;
		if (UMaterialInterface* Base = Box->GetMaterial(0))
		{
			UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(Base, this);
			if (MID)
			{
				MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(1.f, 1.f, 1.f, 1.f));
				Box->SetMaterial(0, MID);
			}
		}
	}
}
