#include  <cstdint>
#include <cstddef>
#include <iostream>
#include <array>

struct NrTiming
{
    uint16_t sfn = 0; //0 to 1023
    uint8_t slot = 0; // 0 to 10 * 2 ^ nu
};

NrTiming g_nr_timing;

void calcSynSlotFromTicks(uint64_t curr_tick, uint8_t numerology)
{
    uint8_t slot = curr_tick % (10 * (0x1u << numerology));
    uint16_t sfn = curr_tick / (10 * (0x1u << numerology)) & (1024 - 1);
    g_nr_timing.slot = slot;
    g_nr_timing.sfn = sfn;
}

// Timer members methods const

using TimerCallBack = void (*) (uint32_t timer_id, uint32_t user_ctx);
enum class TimerPrio : uint8_t {HIGH_PRIO = 0, NORMAL_PRIO = 1};
enum class TimerType :uint16_t
{
    RRC_T300 = 0,
    MAC_HARQ_DL = 1,
    MAC_HARQ_UL = 16,
    MAC_DRX_ON_DUR = 32,
    MAC_BSR_PERIODIC = 33
};
static constexpr std::size_t MAX_SW_TIMER = 10;

struct SwTimerCtx
{
    uint32_t timer_id = 0;
    uint32_t user_ctx = 0; //for which UE, which timer type this timer_id belongs to rnti 31:16 | timer type 15:0
    uint64_t expiry_tick = 0;
    uint32_t periodic_tick = 0; //0 = if not periodity
    TimerPrio prio = TimerPrio::NORMAL_PRIO;
    bool is_active = false;
    TimerCallBack cb = nullptr;
};


class SwTimerManager
{
    private:
        uint64_t curr_tick_;
        std::array<SwTimerCtx, MAX_SW_TIMER> sw_timer_list_{};
        void processPriorityPassSwTimer(uint64_t sys_tick, TimerPrio prio);
    public:
        //retunr timer_id
        int32_t swTimerStart(uint32_t user_ctx, bool periodic, uint32_t duration_tick, TimerPrio prio, TimerCallBack cb);
        bool swTimerStop(uint32_t timer_id);
        void swTimerOnTick(uint64_t sys_tick); // Called in thread , when HW Timer post semaphore on slot tick with sys_tick. Inside this func in thread context call cb func

  
};

int32_t SwTimerManager::swTimerStart(uint32_t user_ctx, bool periodic, uint32_t duration_tick, TimerPrio prio, TimerCallBack cb)
{
    if((duration_tick == 0) || (cb == nullptr)) return -1;
    for (uint32_t i = 0; i < MAX_SW_TIMER; ++i)
    {
        if (!sw_timer_list_[i].is_active)
        {
            sw_timer_list_[i].timer_id     = i;
            sw_timer_list_[i].user_ctx     = user_ctx;
            sw_timer_list_[i].expiry_tick  =
                curr_tick_ + duration_tick;
            sw_timer_list_[i].periodic_tick =
                periodic ? duration_tick : 0;
            sw_timer_list_[i].prio         = prio;
            sw_timer_list_[i].cb           = cb;
            sw_timer_list_[i].is_active    = true;
            return static_cast<int32_t>(i);
        }
    }
    return -1;
}

bool SwTimerManager::swTimerStop(
    uint32_t timer_id)
{

    if ((timer_id >= MAX_SW_TIMER) || (!sw_timer_list_[timer_id].is_active))
    {
        return false;
    }
    SwTimerCtx& t = sw_timer_list_[timer_id];
    t.is_active = false;
    t.cb = nullptr;
    t.timer_id = 0;
    t.user_ctx = 0;
    t.expiry_tick = 0;
    t.periodic_tick = 0;
    t.prio = TimerPrio::NORMAL_PRIO;
    return true;
}

void SwTimerManager::processPriorityPassSwTimer(uint64_t sys_tick, TimerPrio prio)
{
    for(uint32_t i = 0; i < MAX_SW_TIMER; ++i)
    {
        SwTimerCtx& t = sw_timer_list_[i];
        if((t.prio != prio) || (!t.is_active)) continue;
        if((sys_tick >= t.expiry_tick) && (t.is_active))
        {
            TimerCallBack fn = t.cb;
            uint32_t user_ctx = t.user_ctx;

            if(t.periodic_tick != 0)
            {
                t.expiry_tick = sys_tick + t.periodic_tick;
            }
            else
            {
                t.is_active = false;
                t.cb = nullptr;
                t.timer_id = 0;
                t.user_ctx = 0;
                t.expiry_tick = 0;
                t.periodic_tick = 0;
                t.prio = TimerPrio::NORMAL_PRIO;
            }
            if (fn != nullptr) fn(i, user_ctx);
        }
    }
}

void SwTimerManager::swTimerOnTick(uint64_t sys_tick)
{
    curr_tick_ = sys_tick;
    processPriorityPassSwTimer(sys_tick, TimerPrio::HIGH_PRIO);
    processPriorityPassSwTimer(sys_tick, TimerPrio::NORMAL_PRIO);
}

void onHighPrioExpiry(uint32_t id, uint32_t ctx)
{
    std::cout << "High Priority timer expiry cb func " << ctx << "\n";
}

void onMacTimerExpiry(uint32_t id, uint32_t ctx)
{
    std::cout << "Normal Priority timer expiry cb func " << ctx << "\n";
}

int main()
{
    constexpr uint8_t  SCS_MU  = 1; // 30 khz
    uint32_t drx_ctx = 10;
    uint32_t rrc_ctx = 15;

    SwTimerManager mgr;
    mgr.swTimerStart(drx_ctx , false, 4, TimerPrio::NORMAL_PRIO, onMacTimerExpiry);
    mgr.swTimerStart(rrc_ctx, false, 4, TimerPrio::HIGH_PRIO, onHighPrioExpiry);

    for (uint64_t tick = 1; tick <= 5; ++tick)
    {
        calcSynSlotFromTicks(tick, SCS_MU);
        std::cout << " Tick: " << tick
                  << " SFN: " << g_nr_timing.sfn
                  << " Slot: " << (int)g_nr_timing.slot
                  << "\n";
        mgr.swTimerOnTick(tick);
    }
    return 1;
}
