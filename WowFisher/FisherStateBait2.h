#pragma once
#include "FisherStateBase.h"

class FisherStateBait2 : public FisherStateBase
{
public:
    FisherStateBait2(FisherStateType state_type, Fisher* fisher);
    virtual ~FisherStateBait2();

    virtual void OnEnter(void* param) override;
    virtual void OnLeave(void* param) override;
    virtual void Update(int dt) override;

private:
    int m_sub_state;
};

