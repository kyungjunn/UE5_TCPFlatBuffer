// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TCPLoginWiget.generated.h"

class UButton;
class UEditableText;
class UTCPSignupWidget;

/**
 * 
 */
UCLASS()
class TCPFLATBUFFERSAMPLE_API UTCPLoginWiget : public UUserWidget
{
	GENERATED_BODY()
	
public :
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UEditableText* Txt_UserID;

	UPROPERTY(meta = (BindWidget))
	UEditableText* Txt_Password;

	UPROPERTY(meta = (BindWidget))
	UButton* Btn_Login;

	UPROPERTY(meta = (BindWidget))
	UButton* Btn_Signup;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UTCPSignupWidget> SignupWidgetClass;
private:
	UFUNCTION()
	void OnLoginButtonClicked();

	UFUNCTION()
	void OnSignupButtonClicked();
};
