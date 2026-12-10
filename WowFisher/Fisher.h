#pragma once
#pragma execution_character_set("utf-8")
#include "FisherStateDefine.h"
#include <Windows.h>
#include <list>
#include <string>

const int MAX_BAIT_TIME = 10 * 60; // 鱼饵持续时间，单位秒
const int MAX_BITE_TIME = 23; // 最长等待咬钩时间，单位秒

enum FisherFlag
{
    Classic = 0x01 << 0,
};

class MouseBase;
class KeyboardBase;
class FishingSoundListener;
class FisherStateMachine;

class Fisher
{
    friend static UINT __stdcall FishingTheadProc(LPVOID param);
    friend class FisherStateCheckBait;
    friend class FisherStateBait;
    friend class FisherStateBait2;
    friend class FisherStateCasting;
    friend class FisherStateFindFloat;
    friend class FisherStateWaitBite;
    friend class FisherStatePullUp;
    friend class FisherStatePullUpByKey;
    friend class FisherStateWaitFloatHide;
    friend class FisherStateJump;
public:
    Fisher(HWND hwnd, int x, int y, int w, int h);
    ~Fisher();

    bool Init();
    void SetWowHWnd(HWND hwnd);
    void SetMainHWnd(HWND hwnd);

    bool Start();
    void Stop();

    void NotifyBite(); // used by FishingSoundListener.

    void SetAmpL(float ampL);
    void SetAmpH(float ampH);
    void SetSilentMax(int count);
    void SetSoundMin(int count);

    void SetMaxDtw(int value);
    void SetFishingTime(int value);

    void SetHotkeyThrow(DWORD hotkey);
    void SetHotkeyBite1(DWORD hotkey);
    void SetHotkeyBite2(DWORD hotkey);
    void SetHotkeyBite3(DWORD hotkey);
    void SetHotkeyPullUp(DWORD hotkey);
    bool HasHotkeyPullUp() const;

    void SetClassicMode(bool value);
    void SetBait2Pos(POINT point);

    int GetThrowCount();
    int GetFindFloatFailCount();
    int GetTimeoutCount();

    void SetThrowCount(int count);
    void SetFindFloatFailCount(int count);
    void SetTimeoutCount(int count);

private:
    void PressKeyboard(int key);
    void PressKey(int key, const std::string& modifiers);
    void PressKey(int key);

    FisherStateMachine& GetStateMachine();

    void SetBaitTime(time_t time);
    time_t GetBaitTime() const;

    bool HasFlag(FisherFlag flag) const;
    void SetFlag(FisherFlag flag, bool value);

    void StartFishing();
    void Casting();
    bool FindFloat();
    bool StartListenBite();
    void StopListenBite();
    bool HasBite() const;
    void DoBait2();
    void PullUp();
    void PullUpByKey();
    void Jump();
    bool NeedJump() const;
    void TurnEnd();

    void PrintStatus(LPCWSTR msg);

private:
    HWND m_hWndWOW; // 魔兽世界窗口句柄
    HWND m_hWndMain;

    time_t m_startTime;
    time_t m_jumpTime; // 跳跃时间
    time_t m_baitTime; // 上饵时间
    bool m_bHasBite; // 是否已咬钩
    POINT m_floatPoint;
    POINT m_bait2Point;

    DWORD m_hotkeyThrow;
    DWORD m_hotkeyBite1;
    DWORD m_hotkeyBite2;
    DWORD m_hotkeyBite3;
    DWORD m_hotkeyPullUp;

    int m_throwCount;
    int m_findFloatFailCount;
    int m_timeoutCount;

    int m_fishingTime;

    std::list<POINT> m_points;

    MouseBase* m_mouse;
    KeyboardBase* m_keyboard;
    FishingSoundListener* m_sound;
    FisherStateMachine* m_state_machine;

    HANDLE m_hThreadFishing;

    bool m_bInited;
    bool m_bFishing;
    int  m_flag;

    std::wstring m_wowPath;
    std::wstring m_screenshotPath;
};

