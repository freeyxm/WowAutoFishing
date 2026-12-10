#pragma execution_character_set("utf-8")
#include "stdafx.h"
#include "FisherStatePullUpByKey.h"
#include "FisherStateMachine.h"
#include "Fisher.h"


FisherStatePullUpByKey::FisherStatePullUpByKey(FisherStateType state_type, Fisher* fisher)
    : FisherStateBase(state_type, fisher)
{}

FisherStatePullUpByKey::~FisherStatePullUpByKey()
{}

void FisherStatePullUpByKey::OnEnter(void* param)
{
    m_fisher->PullUpByKey();
    m_timer = 500;
}

void FisherStatePullUpByKey::OnLeave(void* param)
{}

void FisherStatePullUpByKey::Update(int dt)
{
    FisherStateBase::Update(dt);

    if (m_timer <= 0)
    {
        m_fisher->GetStateMachine().GotoState(FisherStateType::FisherState_WaitFloatHide);
    }
}
