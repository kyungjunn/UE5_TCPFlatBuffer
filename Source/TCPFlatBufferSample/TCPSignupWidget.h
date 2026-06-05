// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TCPSignupWidget.generated.h"

class UButton;
class UEditableText;

/**
 * 
 */
UCLASS()
class TCPFLATBUFFERSAMPLE_API UTCPSignupWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UEditableText* Txt_UserID;

	UPROPERTY(meta = (BindWidget))
	UEditableText* Txt_Password;

	UPROPERTY(meta = (BindWidget))
	UEditableText* Txt_Name;

	UPROPERTY(meta = (BindWidget))
	UButton* Btn_Signup;

private:
	UFUNCTION()
	void OnSignupButtonClicked();
};
