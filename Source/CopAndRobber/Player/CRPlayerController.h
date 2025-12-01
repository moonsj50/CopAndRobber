// CRPlayerController.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CRPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class COPANDROBBER_API ACRPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	ACRPlayerController(); // 생성자 선언

protected:
	// Begin PlayerController Interface
	virtual void BeginPlay() override; // 플레이어가 게임에 들어오면 처음 한 번 호출돼.

public:
	// 서버에 플레이어 역할 요청 등의 함수를 여기에 선언할 수 있어.
	// (나중에 필요하면 추가하자!)
};
