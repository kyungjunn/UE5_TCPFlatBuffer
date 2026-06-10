// Fill out your copyright notice in the Description page of Project Settings.

#include "TitlePC.h"
#include "TitleWidgetBase.h"
#include "TCPFlatBufferSample/TCPClientSubsystem.h"
 
void ATitlePC::BeginPlay()
{
	Super::BeginPlay();

	UGameInstance* GI = GetGameInstance();
	if (GI)
	{
		UTCPClientSubsystem* TCP = GI->GetSubsystem<UTCPClientSubsystem>();
		if (!TCP->IsConncted())
		{
			TCP->Connect("127.0.0.1", 35000);
		}
	}

	//include path
	FSoftClassPath TitleWidgetClass(TEXT("/Script/UMGEditor.WidgetBlueprint'/Game/Blueprints/Title/WBP_Title.WBP_Title_C'"));

	//include
	UClass* WidgetClass = TitleWidgetClass.TryLoadClass<UTitleWidgetBase>();

	if (WidgetClass && IsLocalPlayerController())
	{
		UTitleWidgetBase* WidgetObject = CreateWidget<UTitleWidgetBase>(this, WidgetClass);

		if (WidgetObject)
		{
			WidgetObject->AddToViewport();
		}
	}

	bShowMouseCursor = true;

	SetInputMode(FInputModeUIOnly());
	
}