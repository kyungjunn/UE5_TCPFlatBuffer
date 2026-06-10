// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TitlePC.generated.h"

class UTCPClientSubsystem;

/**
 * 
 */
UCLASS()
class TCPFLATBUFFERSAMPLE_API ATitlePC : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	
};
