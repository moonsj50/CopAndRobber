// CRGameMode.cpp


#include "CRGameMode.h"
#include "CopAndRobber/Player/CRPlayerController.h"
#include "CRPlayerState.h"

ACRGameMode::ACRGameMode()
{
	PlayerControllerClass = ACRPlayerController::StaticClass();
	PlayerStateClass = ACRPlayerState::StaticClass();
}

void ACRGameMode::BeginPlay()
{
	Super::BeginPlay();
}

void ACRGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	PlayerCount++;
	PlayerControllerList.Add(NewPlayer);

	ACRPlayerState* NewPlayerState = NewPlayer->GetPlayerState<ACRPlayerState>();

	if (NewPlayerState)
	{
		// 이전에 사용하던 bHasPolice와 bHasThief 대신 bHasCop과 bHasRobber를 사용할 거야.
		// 이 변수들은 ACRGameMode 클래스의 private 멤버로 선언되어 있어야 해!
		// (혹시 안 해놨다면 ACRGameMode.h에 추가해줘!)
		// private:
		//     bool bHasCop = false;
		//     bool bHasRobber = false;

		if (!bHasCop && !bHasRobber) // 아직 아무도 역할을 받지 않았다면 (첫 번째 플레이어)
		{
			if (FMath::RandBool())
			{
				NewPlayerState->SetPlayerRole(true);  // Cop으로 설정
				bHasCop = true;
				UE_LOG(LogTemp, Warning, TEXT("Player %s assigned as Cop (first player)."), *NewPlayer->GetName());
			}
			else
			{
				NewPlayerState->SetPlayerRole(false); // Robber로 설정
				bHasRobber = true;
				UE_LOG(LogTemp, Warning, TEXT("Player %s assigned as Robber (first player)."), *NewPlayer->GetName());
			}
		}
		else if (bHasCop && !bHasRobber) // Cop은 있는데 Robber가 없다면 (두 번째 플레이어, Cop이 먼저 접속)
		{
			NewPlayerState->SetPlayerRole(false); // Robber로 설정
			bHasRobber = true;
			UE_LOG(LogTemp, Warning, TEXT("Player %s assigned as Robber (second player, Cop already taken)."), *NewPlayer->GetName());
		}
		else if (!bHasCop && bHasRobber) // Robber는 있는데 Cop이 없다면 (두 번째 플레이어, Robber가 먼저 접속)
		{
			NewPlayerState->SetPlayerRole(true);  // Cop으로 설정
			bHasCop = true;
			UE_LOG(LogTemp, Warning, TEXT("Player %s assigned as Cop (second player, Robber already taken)."), *NewPlayer->GetName());
		}
		else // 이미 Cop과 Robber 모두 할당된 상태 (세 번째 플레이어부터)
		{
			NewPlayerState->SetPlayerRole(false); // 일단 기본값 Robber로 두고 (의미는 없어)
			UE_LOG(LogTemp, Warning, TEXT("Player %s joined, but both roles are taken. No specific role assigned."), *NewPlayer->GetName());
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("NewPlayerState is null for %s. Check PlayerStateClass in GameMode."), *NewPlayer->GetName());
	}

	// 두 플레이어 모두 접속하고 역할이 할당되면 게임 시작을 알릴 수 있어!
	if (bHasCop && bHasRobber) // 조건문도 변경
	{
		UE_LOG(LogTemp, Warning, TEXT("All players connected and roles assigned! Game can now start."));
		// TODO: 게임 시작 로직 (예: 타이머 시작, 캐릭터 스폰 위치 등)
	}
}
