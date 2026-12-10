#pragma execution_character_set("utf-8")
#include "stdafx.h"
#include "FisherStatePullUp.h"
#include "FisherStateMachine.h"
#include "Fisher.h"


FisherStatePullUp::FisherStatePullUp(FisherStateType state_type, Fisher* fisher)
    : FisherStateBase(state_type, fisher)
{
}

FisherStatePullUp::~FisherStatePullUp()
{
}

void FisherStatePullUp::OnEnter(void* param)
{
    m_fisher->PullUp();
    m_timer = 500;
}

void FisherStatePullUp::OnLeave(void* param)
{
}

void FisherStatePullUp::Update(int dt)
{
    FisherStateBase::Update(dt);

    if (m_timer <= 0)
    {
        m_fisher->GetStateMachine().GotoState(FisherStateType::FisherState_WaitFloatHide);
    }
}
