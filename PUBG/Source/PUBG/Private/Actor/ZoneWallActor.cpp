// Fill out your copyright notice in the Description page of Project Settings.

#include "Actor/ZoneWallActor.h"

#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AZoneWallActor::AZoneWallActor()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = false;
	SetCanBeDamaged(false);
	SetActorEnableCollision(false);

	WallMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("ZoneWallMesh"));
	RootComponent = WallMesh;
	WallMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WallMesh->SetGenerateOverlapEvents(false);
	WallMesh->CastShadow = false;
	WallMesh->SetCastShadow(false);

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> ZoneWallMat(TEXT("/Game/ZoneWall/M_ZoneWall"));
	if (ZoneWallMat.Succeeded())
	{
		WallMaterial = ZoneWallMat.Object;
	}
	else
	{
		static ConstructorHelpers::FObjectFinder<UMaterialInterface> DefaultMat(TEXT("/Engine/EngineMaterials/DefaultMaterial"));
		if (DefaultMat.Succeeded())
		{
			WallMaterial = DefaultMat.Object;
		}
	}
}

void AZoneWallActor::BeginPlay()
{
	Super::BeginPlay();

	EnsureMaterial();
}

void AZoneWallActor::EnsureMaterial()
{
	if (WallMesh && WallMaterial && !WallMID)
	{
		WallMID = UMaterialInstanceDynamic::Create(WallMaterial, this);
		if (WallMID)
		{
			WallMID->SetVectorParameterValue(TEXT("Color"), WallColor);
			WallMID->SetScalarParameterValue(TEXT("Glow"), 1.0f);
			WallMID->SetScalarParameterValue(TEXT("OpacityOuter"), WallOpacity);
			WallMID->SetScalarParameterValue(TEXT("OpacityInner"), WallOpacity);
			WallMID->SetScalarParameterValue(TEXT("Roughness"), 0.9f);
			WallMesh->SetMaterial(0, WallMID);
		}
	}
}

void AZoneWallActor::SetWallVisible(bool bVisible)
{
	if (WallMesh)
	{
		WallMesh->SetVisibility(bVisible, true);
	}
}

void AZoneWallActor::UpdateWallGeometry(const FVector& Center, float Radius)
{
	if (Radius <= 1.f)
	{
		SetWallVisible(false);
		return;
	}

	SetWallVisible(true);
	SetActorLocation(FVector(Center.X, Center.Y, Center.Z));

	if (FMath::Abs(Radius - BuiltRadius) > RebuildThreshold)
	{
		RebuildMesh(Radius);
	}
}

void AZoneWallActor::RebuildMesh(float Radius)
{
	if (!WallMesh || Segments < 8 || Radius <= 1.f) return;

	const float EffectiveHeight = FMath::Max(WallHeight, Radius * WallHeightRatio);
	const float DownDepth = FMath::Max(WallBottomOffset, Radius * WallBottomRatio);
	const float Z0 = -DownDepth;
	const float Z1 = EffectiveHeight;

	TArray<FVector> Vertices;
	TArray<int32> Triangles;
	TArray<FVector> Normals;
	TArray<FVector2D> UVs;
	TArray<FLinearColor> Colors;
	TArray<FProcMeshTangent> Tangents;

	Vertices.Reserve((Segments + 1) * 2);
	Normals.Reserve((Segments + 1) * 2);
	UVs.Reserve((Segments + 1) * 2);
	Colors.Reserve((Segments + 1) * 2);

	for (int32 i = 0; i <= Segments; ++i)
	{
		const float Angle = (static_cast<float>(i) / static_cast<float>(Segments)) * 2.f * PI;
		const float DirX = FMath::Cos(Angle);
		const float DirY = FMath::Sin(Angle);
		const float X = DirX * Radius;
		const float Y = DirY * Radius;
		const FVector Normal(DirX, DirY, 0.f);
		const float U = static_cast<float>(i) / static_cast<float>(Segments);

		Vertices.Add(FVector(X, Y, Z0));
		Vertices.Add(FVector(X, Y, Z1));
		Normals.Add(Normal);
		Normals.Add(Normal);
		UVs.Add(FVector2D(U, 0.f));
		UVs.Add(FVector2D(U, 1.f));
		Colors.Add(WallColor);
		Colors.Add(WallColor);
		Tangents.Add(FProcMeshTangent(0.f, 1.f, 0.f));
		Tangents.Add(FProcMeshTangent(0.f, 1.f, 0.f));
	}

	Triangles.Reserve(Segments * 6);
	for (int32 i = 0; i < Segments; ++i)
	{
		const int32 Base = i * 2;
		Triangles.Add(Base);
		Triangles.Add(Base + 2);
		Triangles.Add(Base + 1);

		Triangles.Add(Base + 1);
		Triangles.Add(Base + 2);
		Triangles.Add(Base + 3);
	}

	WallMesh->ClearAllMeshSections();
	WallMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, Tangents, false);

	if (WallMID)
	{
		WallMesh->SetMaterial(0, WallMID);
	}
	else
	{
		EnsureMaterial();
	}

	BuiltRadius = Radius;
}
