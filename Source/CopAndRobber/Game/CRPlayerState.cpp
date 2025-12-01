// CRPlayerState.cpp


#include "CRPlayerState.h"
#include "Net/UnrealNetwork.h" // 네트워크 복제를 위한 헤더

ACRPlayerState::ACRPlayerState()
	: bIsCop(false) // 기본값은 Robber(도둑)로 설정해두자! (false)
{
}

void ACRPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// bIsCop 변수를 서버와 모든 클라이언트에게 복제하도록 등록
	DOREPLIFETIME(ACRPlayerState, bIsCop); // 여기도 bIsCop으로 변경!
}

void ACRPlayerState::SetPlayerRole(bool IsCop) // 매개변수 이름도 IsCop으로!
{
	bIsCop = IsCop; // 변수 대입도 bIsCop으로!

	if (bIsCop) // 조건문도 bIsCop으로!
	{
		UE_LOG(LogTemp, Warning, TEXT("Player %s is now a Cop."), *GetName()); // 로그 메시지도 "Cop"으로!
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Player %s is now a Robber."), *GetName()); // 로그 메시지도 "Robber"으로!
	}
}
