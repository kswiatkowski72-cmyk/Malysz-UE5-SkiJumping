#include "SkiHUD.h"
#include "SkiJumper.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

void ASkiHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas || !GEngine) return;

	ASkiJumper* Jumper = Cast<ASkiJumper>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (!Jumper) return;

	UFont* Font = GEngine->GetLargeFont();
	float Scale = 1.15f;

	// 1. T³o górnego paska statusu (pó³przezroczysty czarny pasek)
	DrawRect(FLinearColor(0.0f, 0.0f, 0.0f, 0.65f), 20.0f, 20.0f, 920.0f, 110.0f);

	FString HillName = Jumper->bCurrentHillIsMammoth ? TEXT("PLANICA K-200 / HS-240") : TEXT("ZAKOPANE K-120 / HS-134");
	FString ModeText = Jumper->bIsDemoMode ? TEXT(" [TRYB DEMO]") : TEXT("");
	FString Header = FString::Printf(TEXT("SKOCZNIA: %s%s  |  ZAWODNIK: %s  |  SERIA: %d / 2"),
		*HillName, *ModeText, *Jumper->CurrentPlayerName, Jumper->CurrentRound);
	DrawText(Header, FLinearColor::White, 35.0f, 30.0f, Font, Scale);

	// 2. Informacja o belce, œwietle i wietrze
	FString LightText = Jumper->bGreenLight ? TEXT("[ZIELONE SWIATLO - SKACZ]") : TEXT("[CZERWONE SWIATLO - CZEKAJ]");
	FLinearColor LightColor = Jumper->bGreenLight ? FLinearColor::Green : FLinearColor::Red;

	FString WindInfo = FString::Printf(TEXT("Belka: %d/15   |   Wiatr (Gora / Prog / Dol): %.1f / %.1f / %.1f m/s   |   %s"),
		Jumper->CurrentGate, Jumper->WindTop, Jumper->WindMid, Jumper->WindBottom, *LightText);
	DrawText(WindInfo, LightColor, 35.0f, 65.0f, Font, 1.0f);

	// 3. Pasek sterowania
	DrawText(TEXT("[SPACJA] Start/Wybicie/Telemark  |  [Strzalki] Belka  |  [R] Restart  |  [D] Demo  |  [M] Menu Glowne"),
		FLinearColor(0.8f, 0.9f, 1.0f, 1.0f), 35.0f, 98.0f, Font, 0.85f);

	// 4. Licznik na ¿ywo (Prêdkoœæ / Odleg³oœæ / Wynik)
	DrawRect(FLinearColor(0.0f, 0.0f, 0.0f, 0.65f), 20.0f, 145.0f, 440.0f, 95.0f);

	float SpeedKmh = (Jumper->Velocity.Size() / 100.0f) * 3.6f;
	DrawText(FString::Printf(TEXT("Predkosc: %.1f km/h   |   Kat lotu: %.1f st."), SpeedKmh, Jumper->CurrentPitchAngle),
		FLinearColor::White, 35.0f, 155.0f, Font, 1.05f);

	DrawText(FString::Printf(TEXT("ODLEGLOSC: %.1f m"), Jumper->JumpDistanceMeters),
		FLinearColor(0.2f, 1.0f, 0.4f, 1.0f), 35.0f, 192.0f, Font, 1.35f);

	// 5. Tabela wyników TOP 5 po prawej stronie ekranu (zawsze widoczna w .exe!)
	float TableX = Canvas->SizeX - 460.0f;
	if (TableX > 960.0f)
	{
		DrawRect(FLinearColor(0.0f, 0.0f, 0.0f, 0.65f), TableX, 20.0f, 440.0f, 210.0f);
		DrawText(TEXT("KLASYFIKACJA PUCHARU SWIATA (TOP 5)"), FLinearColor(1.0f, 0.75f, 0.0f, 1.0f), TableX + 15.0f, 30.0f, Font, 1.0f);

		int32 MaxRows = FMath::Min(5, Jumper->Leaderboard.Num());
		for (int32 i = 0; i < MaxRows; i++)
		{
			FString Row = FString::Printf(TEXT("%d. %s  -  %.1f m  (%.1f pkt)"),
				i + 1, *Jumper->Leaderboard[i].PlayerName, Jumper->Leaderboard[i].Distance, Jumper->Leaderboard[i].TotalPoints);
			FLinearColor RowCol = (Jumper->Leaderboard[i].PlayerName == Jumper->CurrentPlayerName) ? FLinearColor::Green : FLinearColor::White;
			DrawText(Row, RowCol, TableX + 15.0f, 65.0f + (i * 30.0f), Font, 0.95f);
		}
	}
}
