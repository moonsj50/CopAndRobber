// CRGameMode.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CRGameMode.generated.h"

/**
 * 
 */
UCLASS()
class COPANDROBBER_API ACRGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	ACRGameMode();

protected:
	// 게임 시작 시 초기화
	virtual void BeginPlay() override;

	// 플레이어가 성공적으로 로그인하면 호출됩니다.
	// 여기서 역할 할당을 처리할 거야!
	virtual void PostLogin(APlayerController* NewPlayer) override;

private:
	// 현재 접속한 플레이어의 수를 추적할 변수
	int32 PlayerCount = 0;

	// 각 플레이어에게 경찰 또는 도둑 역할을 부여했는지 추적
	bool bHasCop = false; // 경찰이 이미 할당되었는지
	bool bHasRobber = false;  // 도둑이 이미 할당되었는지

	// 이미 역할이 부여된 플레이어 컨트롤러를 저장 (선택 사항이지만, 나중에 유용할 수 있어)
	TArray<APlayerController*> PlayerControllerList;
};
