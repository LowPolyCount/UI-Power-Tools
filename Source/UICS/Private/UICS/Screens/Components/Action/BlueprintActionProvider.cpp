// Copyright 2026 Joel Gonzales and contributors. See LICENSE for further information


#include "UICS/Screens/Components/Action/BlueprintActionprovider.h"
#include "UICS/Screens/Components/IUICSAccessor.h"

UFunction* UBlueprintActionProvider::ResolveMemberReference(const FMemberReference& Ref)
{
	UFunction* RetVal = nullptr;
	if (UObjectBaseUtility* Screen = GetImplementingOuterObject(UUICSScreenAccessor::StaticClass()))
	{
		RetVal = Ref.ResolveMember<UFunction>(Screen->GetClass());
	}

	return RetVal;
}

void UBlueprintActionProvider::ProcessFuncFromResolveMember(UFunction* Func, void* Args)
{
	if (UObject* Screen = Cast<UObject>(GetImplementingOuterObject(UUICSScreenAccessor::StaticClass())))
	{
		Screen->ProcessEvent(Func, Args);
	}
}

bool UBlueprintActionProvider::NativeCanExecuteAction(UObject* Entry)
{
	//@note: No Need to call Super since Blueprint is handled in this class 
	
	bLastActionResult = false;
	if (UFunction* Func = ResolveMemberReference(BindableEvents.CanExecuteAction))
	{
		struct FParams {
			UActionScreenComponentProvider* CallingActionProvider;
			UActionScreenComponent* ParentActionComponent;
			UObject* Entry;
			bool bRetVal;
			} Args = { this, GetParent(), Entry, false };

		ProcessFuncFromResolveMember(Func, &Args);
		bLastActionResult = Args.bRetVal;
	}

	return bLastActionResult;
}

bool UBlueprintActionProvider::NativeExecuteAction(UObject* Entry)
{
	//@note: No Need to call Super since Blueprint is handled in this class
	
	bLastActionResult = false;
	if (UFunction* Func = ResolveMemberReference(BindableEvents.ExecuteAction))
	{
		struct FParams {
			UActionScreenComponentProvider* CallingActionProvider;
			UActionScreenComponent* ParentActionComponent;
			UObject* Entry;
			bool bRetVal;
		} Args = { this, GetParent(), Entry, false };

		ProcessFuncFromResolveMember(Func, &Args);
		bLastActionResult = Args.bRetVal;
	}

	return bLastActionResult;
}