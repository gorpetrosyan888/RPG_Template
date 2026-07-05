// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SettingsMenu.generated.h"

class UButton;
class UComboBoxString;
class UCheckBox;
class USlider;
class UGameUserSettings;

UCLASS()
class DINOSURGE_API USettingsMenu : public UUserWidget
{
	GENERATED_BODY()
public:


	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ApplyButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CancelButton;


	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ResetButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UComboBoxString> Resolution;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UComboBoxString> Window_Mode;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UComboBoxString> Overall_Scalability;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UComboBoxString> View_Distance;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UComboBoxString> Shadows;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UComboBoxString> Textures;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UComboBoxString> Effects;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UComboBoxString> Foliage;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UComboBoxString> Post_Processing;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UComboBoxString> Anti_Aliasing;


	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCheckBox> VSync;


	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USlider> FrameRateLimit;


	virtual void NativeConstruct() override;

	UPROPERTY()
	TObjectPtr<UGameUserSettings> Settings;


	UFUNCTION()
	void LoadSettingsUI();
	UFUNCTION()
	void ApplySettingsUI();
	UFUNCTION()
	void ResetSettingsUI();
	UFUNCTION()
	void BindButtons();
	UFUNCTION()
	void CloseMenuUI();

	UPROPERTY()
	TMap<FString, FIntPoint> ResolutionMap;

	//UPROPERTY()
	TMap<FString, EWindowMode::Type> WindowModeMap;

	UPROPERTY()
	TMap<FString, int32> OverallQualityMap;

	//UFUNCTION()
	void ApplySettingsQuality
	(UComboBoxString* Combo, TFunction<void(int32)> Setter);


	//UFUNCTION()
	void ApplySettinsWindowMode
	(UComboBoxString* ComboBox, TFunction<void(EWindowMode::Type)> Setter);

	//UFUNCTION()
	void ApplySettingsResolution(UComboBoxString* ComboBox, TFunction<void(FIntPoint)> Setter);

	void LoadSettingsQuality(UComboBoxString* ComboBox, int32 value);


	void LoadSettingsWindowMode(UComboBoxString* ComboBox, EWindowMode::Type Type);

	void LoadSettingsResolution(UComboBoxString* ComboBox, FIntPoint value);

	UFUNCTION()
	void ApplyToAllUI(FString SelectedItem, ESelectInfo::Type Type);

};
