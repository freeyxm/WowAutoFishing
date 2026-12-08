#pragma execution_character_set("utf-8")
#include "stdafx.h"
#include "FisherStateBait2.h"
#include "FisherStateMachine.h"
#include "Fisher.h"

enum SubState {
    None = 0,
    ShowUI = 1,
    PressBite = 2,
    DoBait = 3,
    HideUI = 4,
    Finish = 5,
};

FisherStateBait2::FisherStateBait2(FisherStateType state_type, Fisher* fisher)
    : FisherStateBase(state_type, fisher)
    , m_sub_state(0)
{
}

FisherStateBait2::~FisherStateBait2()
{
}

void FisherStateBait2::OnEnter(void* param)
{
    m_fisher->PrintStatus(L"上饵2...\n");
    m_sub_state = SubState::ShowUI;
    m_timer = 0;
}

void FisherStateBait2::OnLeave(void* param)
{
}

void FisherStateBait2::Update(int dt)
{
    FisherStateBase::Update(dt);

    if (m_fisher->m_hotkeyBite1 == 0)
    {
        m_fisher->PrintStatus(L"未设置鱼饵按键.\n");
        m_fisher->SetBaitTime(time(NULL));
        m_fisher->GetStateMachine().GotoState(FisherStateType::FisherState_ThrowPole);
        return;
    }

    if (m_timer > 0)
    {
        return;
    }

    switch (m_sub_state) {
    case SubState::ShowUI:
        m_fisher->PressKey('Z', "A");
        m_sub_state = SubState::PressBite;
        SetRandomTimer(200);
        break;
    case SubState::PressBite:
        m_fisher->PressKeyboard(m_fisher->m_hotkeyBite1);
        m_sub_state = SubState::DoBait;
        SetRandomTimer(500);
        break;
    case SubState::DoBait:
        m_fisher->DoBait2();
        m_sub_state = SubState::HideUI;
        SetRandomTimer(5500);
        break;
    case SubState::HideUI:
        m_fisher->PressKey('Z', "A");
        m_sub_state = SubState::Finish;
        SetRandomTimer(200);
        break;
    case SubState::Finish:
        m_fisher->SetBaitTime(time(NULL));
        m_fisher->GetStateMachine().GotoState(FisherStateType::FisherState_ThrowPole);
        break;
    }
}
