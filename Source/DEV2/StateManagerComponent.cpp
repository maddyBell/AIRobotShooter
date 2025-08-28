#include "StateManagerComponent.h"
UStateManagerComponent::UStateManagerComponent()
{

	PrimaryComponentTick.bCanEverTick = true;

}


// Called when the game starts
void UStateManagerComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UStateManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (bCanTickState)
	{
		CurrentState->TickState();
	}

	if (bDebug)
	{
		if (CurrentState)
		{
			GEngine->AddOnScreenDebugMessage(-1, 0.0f, FColor::Green,this->GetOwner()->GetName() + "'s current state: " + CurrentState->StateDisplayName.GetPlainNameString());
			if (StateHistory.Num()>0)
			{
				for (int32 i = 0; i<StateHistory.Num(); i++)
				{
					GEngine->AddOnScreenDebugMessage(-1, 0.0f, FColor::Purple, this->GetOwner()->GetName() + "'s past state" + FString::FromInt(i)+ " " + StateHistory[i]->GetName());
				}
			}
		}
	}
}

void UStateManagerComponent::SwitchStateByKey(FString StateKey)
{
	UStateBase* NewState = StateMap.FindRef(StateKey);

	if (NewState->IsValidLowLevel())
	{
		// and if there is no current state, it means we are at init
		if (!CurrentState)
		{
			CurrentState = NewState;
		}
		else
		{
			if (CurrentState->GetClass() == NewState->GetClass() && CurrentState->bCanRepeat == false)
			{
				if (bDebug)
				{
					GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, this->GetOwner()->GetName() = "'s state switch failed." + CurrentState->StateDisplayName.GetPlainNameString() + " is not repeatable!", true);
				}
				else
				{
					bCanTickState = false;
					CurrentState->OnExitState();

					if (StateHistory.Num()<StateHistoryLength)
					{
						StateHistory.Push(CurrentState);
					}
					else
					{
						StateHistory.RemoveAt(0);
						StateHistory.Push(CurrentState);
					}
					CurrentState = NewState;
				}
			}
			if (CurrentState)
			{
				CurrentState->OnEnterState(GetOwner());
				bCanTickState = true;
			}

			else
			{
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, this->GetOwner()->GetName() + "'s state switch failed." + "Invalid state!");

			}
		}
	}
}

void UStateManagerComponent::SwitchState(UStateBase* NewState)
{
}

void UStateManagerComponent::InitStateManager()
{
	SwitchStateByKey(InitialState);
}

void UStateManagerComponent::InitializeStates()
{
	for (auto It = AvailableStates.CreateConstIterator(); It; ++It)
	{
		UStateBase* State = NewObject<UStateBase>(this, It->Value);
		StateMap.Add(It->Key, State);
	}
}