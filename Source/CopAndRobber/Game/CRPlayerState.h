// CRPlayerState.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "CRPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class COPANDROBBER_API ACRPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	ACRPlayerState();

	// 플레이어 역할을 저장할 변수 (Cop인지 Robber인지)
	// 이 변수는 멀티플레이어 환경에서 서버와 클라이언트 간에 동기화되어야 하므로 'Replicated' 설정이 필요해!
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Player Role")
	bool bIsCop; // true면 Cop(경찰), false면 Robber(도둑)으로 설정할 거야.

	// Replicated 변수들을 언리얼 엔진이 어떻게 동기화할지 정의하는 함수
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// 플레이어 역할을 설정하는 함수 (주로 서버에서만 호출될 거야)
	void SetPlayerRole(bool IsCop); // 함수 이름도 좀 더 명확하게 'IsCop'으로 바꿔주자!

	// 플레이어 역할을 가져오는 함수
	bool GetIsCop() const { return bIsCop; }
};
