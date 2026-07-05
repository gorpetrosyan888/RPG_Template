// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/SettingsMenu.h"
#include "GameFramework/GameUserSettings.h"
#include "Components/ComboBoxString.h"
#include "Components/CheckBox.h"
#include "Components/Slider.h"
#include "Components/Button.h"


void USettingsMenu::NativeConstruct()
{
	Super::NativeConstruct();

	Settings = GEngine->GetGameUserSettings();
	

	WindowModeMap.Add("Fullscreen", EWindowMode::Fullscreen);
	WindowModeMap.Add("Windowed", EWindowMode::Windowed);
	WindowModeMap.Add("Borderless", EWindowMode::WindowedFullscreen);

	ResolutionMap.Add(TEXT("1280x720"), FIntPoint(1280, 720));
	ResolutionMap.Add(TEXT("1920x1080"), FIntPoint(1920, 1080));
	ResolutionMap.Add(TEXT("2560x1440"), FIntPoint(2560, 1440));
	ResolutionMap.Add(TEXT("3840x2160"), FIntPoint(3840, 2160));

	OverallQualityMap.Add(TEXT("Low"), 0);
	OverallQualityMap.Add(TEXT("Medium"), 1);
	OverallQualityMap.Add(TEXT("High"), 2);
	OverallQualityMap.Add(TEXT("Epic"), 3);
	OverallQualityMap.Add(TEXT("Cinematic"), 4);

	Overall_Scalability->OnSelectionChanged.AddDynamic(this, &ThisClass::ApplyToAllUI);


	LoadSettingsUI();

	BindButtons();
	
}
void USettingsMenu::LoadSettingsUI()
{
	
	LoadSettingsQuality(Anti_Aliasing, Settings->GetAntiAliasingQuality());
	LoadSettingsQuality(Post_Processing, Settings->GetPostProcessingQuality());
	LoadSettingsQuality(Foliage, Settings->GetFoliageQuality());
	LoadSettingsQuality(Effects, Settings->GetVisualEffectQuality());
	LoadSettingsQuality(Textures, Settings->GetTextureQuality());
	LoadSettingsQuality(Shadows, Settings->GetShadowQuality());
	LoadSettingsQuality(View_Distance, Settings->GetViewDistanceQuality());
	Overall_Scalability->SetSelectedOption(FString("Epic"));
	Resolution->SetSelectedOption(FString("1920x1080"));
	LoadSettingsQuality(Overall_Scalability, Settings->GetOverallScalabilityLevel());
	
	LoadSettingsWindowMode(Window_Mode, Settings->GetFullscreenMode());

	LoadSettingsResolution(Resolution, Settings->GetScreenResolution());
}

void USettingsMenu::ApplySettingsUI()
{
	if (Settings)
	{
#pragma region Quailty
		

		ApplySettingsQuality(Anti_Aliasing, [this](int32 value)
			{
				Settings->SetAntiAliasingQuality(value);

			});
		ApplySettingsQuality(Post_Processing, [this](int32 value)
			{
				Settings->SetPostProcessingQuality(value);

			});
		ApplySettingsQuality(Foliage, [this](int32 value)
			{
				Settings->SetFoliageQuality(value);

			});
		ApplySettingsQuality(Effects, [this](int32 value)
			{
				Settings->SetVisualEffectQuality(value);

			});
		ApplySettingsQuality(Textures, [this](int32 value)
			{
				Settings->SetTextureQuality(value);

			});
		ApplySettingsQuality(Shadows, [this](int32 value)
			{
				Settings->SetShadowQuality(value);

			});
		ApplySettingsQuality(View_Distance, [this](int32 value)
			{
				Settings->SetViewDistanceQuality(value);

			});
		ApplySettingsQuality(Overall_Scalability, [this](int32 value)
			{



				Settings->SetOverallScalabilityLevel(value);

				

			});
		

#pragma endregion

		ApplySettingsResolution(Resolution, [this](FIntPoint Value) 
			{
				Settings->SetScreenResolution(Value);
			}
		);

		ApplySettinsWindowMode(Window_Mode, [this](EWindowMode::Type Value) 
			{
				Settings->SetFullscreenMode(Value);
			});

		// VSync
		Settings->SetVSyncEnabled(VSync->IsChecked());

		Settings->ApplySettings(false);


		Settings->SaveSettings();
		
	}

}

void USettingsMenu::ResetSettingsUI()
{
	Settings->SetToDefaults();


	Settings->ApplySettings(false);

	Settings->SaveSettings();

	LoadSettingsUI();
}

void USettingsMenu::BindButtons()
{
	ApplyButton->OnClicked.AddDynamic(this, &ThisClass::ApplySettingsUI);

	ResetButton->OnClicked.AddDynamic(this, &ThisClass::ResetSettingsUI);

	CancelButton->OnClicked.AddDynamic(this, &ThisClass::CloseMenuUI);

}

void USettingsMenu::CloseMenuUI()
{
	RemoveFromParent();

	
}

void USettingsMenu::ApplySettingsQuality(UComboBoxString* Combo, TFunction<void(int32)> Setter)
{
	if (const int32* Quality = OverallQualityMap.Find(Combo->GetSelectedOption()))
	{
		Setter(*Quality);
	}
}

void USettingsMenu::ApplySettinsWindowMode(UComboBoxString* ComboBox, TFunction<void(EWindowMode::Type)> Setter)
{
	if (const EWindowMode::Type* Quality = WindowModeMap.Find(ComboBox->GetSelectedOption()))
	{
		Setter(*Quality);
	}

}

void USettingsMenu::ApplySettingsResolution(UComboBoxString* ComboBox, TFunction<void(FIntPoint)> Setter)
{
	if (const FIntPoint* Quality = ResolutionMap.Find(ComboBox->GetSelectedOption()))
	{
		Setter(*Quality);
	}
}

void USettingsMenu::LoadSettingsQuality(UComboBoxString* ComboBox, int32 value)
{
	for(const auto& Pair : OverallQualityMap)
	{
		if (Pair.Value == value)
		{
			ComboBox->SetSelectedOption(Pair.Key);
		}
	}


}

void USettingsMenu::LoadSettingsWindowMode(UComboBoxString* ComboBox, EWindowMode::Type Type)
{
	for(const auto& Pair : WindowModeMap)
	{
		if (Pair.Value == Type)
		{
			ComboBox->SetSelectedOption(Pair.Key);
		}
	}
}

void USettingsMenu::LoadSettingsResolution(UComboBoxString* ComboBox, FIntPoint value)
{
	for(const auto& Pair : ResolutionMap)
	{
		if (Pair.Value == value)
		{
			ComboBox->SetSelectedOption(Pair.Key);
		}
	}
}

void USettingsMenu::ApplyToAllUI(FString SelectedItem, ESelectInfo::Type Type)
{
	Anti_Aliasing->SetSelectedOption(SelectedItem);
	Post_Processing->SetSelectedOption(SelectedItem);
	Foliage->SetSelectedOption(SelectedItem);
	Effects->SetSelectedOption(SelectedItem);
	Textures->SetSelectedOption(SelectedItem);
	Shadows->SetSelectedOption(SelectedItem);
	View_Distance->SetSelectedOption(SelectedItem);
	
	
}






