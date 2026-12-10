#pragma execution_character_set("utf-8")
#include "stdafx.h"
#include "FisherStateCasting.h"
#include "FisherStateMachine.h"
#include "Fisher.h"


FisherStateCasting::FisherStateCasting(FisherStateType state_type, Fisher* fisher)
    : FisherStateBase(state_type, fisher)
{
}

FisherStateCasting::~FisherStateCasting()
{
}

void FisherStateCasting::OnEnter(void* param)
{
    m_fisher->PrintStatus(L"甩竿...\n");
    m_fisher->Casting();

    SetRandomTimer(1500);
}

void FisherStateCasting::OnLeave(void* param)
{
}

void FisherStateCasting::Update(int dt)
{
    FisherStateBase::Update(dt);

    if (m_timer <= 0)
    {
        if (m_fisher->HasHotkeyPullUp())
            m_fisher->GetStateMachine().GotoState(FisherStateType::FisherState_WaitBite);
        else
            m_fisher->GetStateMachine().GotoState(FisherStateType::FisherState_FindFloat);
    }
}
