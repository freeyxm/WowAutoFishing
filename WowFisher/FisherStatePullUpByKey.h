#pragma once
#include "FisherStateBase.h"
class FisherStatePullUpByKey : public FisherStateBase
{
public:
    FisherStatePullUpByKey(FisherStateType state_type, Fisher* fisher);
    virtual ~FisherStatePullUpByKey();

    virtual void OnEnter(void* param) override;
    virtual void OnLeave(void* param) override;
    virtual void Update(int dt) override;
};
