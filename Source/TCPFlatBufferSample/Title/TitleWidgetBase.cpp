// Fill out your copyright notice in the Description page of Project Settings.


#include "TitleWidgetBase.h"
#include "Components/EditableTextBox.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "TCPFlatBufferSample/TCPClientSubsystem.h"
#include "TitlePC.h"


void UTitleWidgetBase::NativeConstruct()
{
	// 직접 바인딩하기
	UserIDTextBox = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("UserIDTextBox")));
	if (UserIDTextBox)
	{

	}

	if (LoginButton)
	{
		SignupButton->OnClicked.RemoveDynamic(this, &UTitleWidgetBase::OnClickedLogin);
		LoginButton->OnClicked.AddDynamic(this, &UTitleWidgetBase::OnClickedLogin);
	}

	if (SignupButton)
	{
		SignupButton->OnClicked.RemoveDynamic(this, &UTitleWidgetBase::OnClickedSignup);
		SignupButton->OnClicked.AddDynamic(this, &UTitleWidgetBase::OnClickedSignup);
	}
}

void UTitleWidgetBase::OnClickedLogin()
{
	UGameInstance* GI = GetGameInstance();
	if (GI)
	{
		UE_LOG(LogTemp, Warning, TEXT("OnClickedLogin"));
		UTCPClientSubsystem* TCP = GI->GetSubsystem<UTCPClientSubsystem>();
		TCP->OnLoginCallback.RemoveDynamic(this, &UTitleWidgetBase::ProcessLogin);
		TCP->OnLoginCallback.AddDynamic(this, &UTitleWidgetBase::ProcessLogin);

		TCP->SendLogin(UserIDTextBox->GetText().ToString(), PasswordTextBox->GetText().ToString());
	}
}

void UTitleWidgetBase::OnClickedSignup()
{
	UGameInstance* GI = GetGameInstance();
	if (GI)
	{
		UTCPClientSubsystem* TCP = GI->GetSubsystem<UTCPClientSubsystem>();
	}
}

void UTitleWidgetBase::ProcessLogin(bool bSuccess, const FString& Message)
{
	UGameInstance* GI = GetGameInstance();
	if (GI)
	{
		UTCPClientSubsystem* TCP = GI->GetSubsystem<UTCPClientSubsystem>();
		MessageBox->SetText(FText::FromString(Message));
	}
}