// Fill out your copyright notice in the Description page of Project Settings.


#include "TCPLoginWiget.h"
#include "Components/Button.h"
#include "Components/EditableText.h"
#include "TCPClientSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "TCPSignupWidget.h"

void UTCPLoginWiget::NativeConstruct()
{
	Super::NativeConstruct();

	if (UGameInstance* GI = GetGameInstance())
	{
		UTCPClientSubsystem* TCPSubsystem = GI->GetSubsystem<UTCPClientSubsystem>();
		if (TCPSubsystem)
		{
			TCPSubsystem->Connect("127.0.0.1", 35000);
		}
	}

	if (Btn_Login)
	{
		Btn_Login->OnClicked.AddDynamic(this, &UTCPLoginWiget::OnLoginButtonClicked);
	}

	if (Btn_Signup)
	{
		Btn_Signup->OnClicked.AddDynamic(this, &UTCPLoginWiget::OnSignupButtonClicked);
	}
}

void UTCPLoginWiget::OnLoginButtonClicked()
{
	if (!Txt_UserID || !Txt_Password)
	{
		return;
	}

	FString UserID = Txt_UserID->GetText().ToString();
	FString Password = Txt_Password->GetText().ToString();

	//FString UserID = TEXT("asd123");
	//FString Password = TEXT("asd123");

	if (UGameInstance* GI = GetGameInstance())
	{
		UTCPClientSubsystem* TCPSubsystem = GI->GetSubsystem<UTCPClientSubsystem>();
		if (TCPSubsystem)
		{
			//UE_LOG(LogTemp, Warning, TEXT("%s %d"), *UserID, UserID.Len());
			TCPSubsystem->SendLogin(UserID, Password);
		}
	}
}

void UTCPLoginWiget::OnSignupButtonClicked()
{
	if (!SignupWidgetClass)
	{
		return;
	}

	UTCPSignupWidget* SignupWidget = CreateWidget<UTCPSignupWidget>(GetWorld(), SignupWidgetClass);
	if (SignupWidget)
	{
		SignupWidget->AddToViewport();
		RemoveFromParent();
	}
}
