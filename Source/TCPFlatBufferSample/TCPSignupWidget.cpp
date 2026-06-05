// Fill out your copyright notice in the Description page of Project Settings.


#include "TCPSignupWidget.h"
#include "Components/Button.h"
#include "Components/EditableText.h"
#include "TCPClientSubsystem.h"

void UTCPSignupWidget::NativeConstruct()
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

	if (Btn_Signup)
	{
		Btn_Signup->OnClicked.AddDynamic(this, &UTCPSignupWidget::OnSignupButtonClicked);
	}
}

void UTCPSignupWidget::OnSignupButtonClicked()
{
	if (!Txt_UserID || !Txt_Password || !Txt_Name)
	{
		return;
	}

	FString UserID = Txt_UserID->GetText().ToString();
	FString Password = Txt_Password->GetText().ToString();
	FString Name = Txt_Name->GetText().ToString();

	if (UserID.IsEmpty() || Password.IsEmpty() || Name.IsEmpty())
	{
		return;
	}

	if (UGameInstance* GI = GetGameInstance())
	{
		UTCPClientSubsystem* TCPSubsystem = GI->GetSubsystem<UTCPClientSubsystem>();
		if (TCPSubsystem)
		{
			// 서버로 회원가입 요청 패킷 전송
			TCPSubsystem->SendSignup(UserID, Password, Name);
		}
	}
}
