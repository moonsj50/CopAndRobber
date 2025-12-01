// CRPlayerController.cpp


#include "CRPlayerController.h"

ACRPlayerController::ACRPlayerController()
{
	// 이곳에서 컨트롤러의 기본 설정을 할 수 있어.
	// 예를 들어, InputComponent 같은 것들.

}

void ACRPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController()) // 현재 클라이언트의 컨트롤러인지 확인!
	{
		bShowMouseCursor = true;
		UE_LOG(LogTemp, Warning, TEXT("ACRPlayerController::BeginPlay - Local Controller Ready!"));
	}
	else // 다른 플레이어의 컨트롤러 (서버에서는 다른 클라이언트의 컨트롤러를 볼 수 있어)
	{
		UE_LOG(LogTemp, Warning, TEXT("ACRPlayerController::BeginPlay - Remote Controller Ready!"));
	}
}