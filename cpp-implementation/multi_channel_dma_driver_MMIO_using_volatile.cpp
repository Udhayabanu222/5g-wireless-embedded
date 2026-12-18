#include <cstdint>
#include <iostream>
#include <cstddef>


struct DmaChReg
{
    volatile uint32_t SRC_ADDR;
    volatile uint32_t DEST_ADDR;
    volatile uint32_t LEN_ADDR;
    volatile uint32_t CH_STAT;
    volatile uint32_t CH_CTRL;
    volatile uint32_t INT_STAT;
    volatile uint32_t INT_CLR;
};

constexpr uint32_t CH_STATE_BUSY = (0x1u << 0);
constexpr uint32_t CH_CTRL_START = (0x1u << 0);
constexpr uint32_t CH_CTRL_IRQ_EN = (0x1u << 1);
constexpr uint32_t INT_STAT_DONE = (0x1u << 0);


class DmaChDriver
{
    private:
        DmaChReg *regs_;
    public:
        static constexpr std::size_t NUM_CH = 4;
        bool halDmaChConfig(const std::size_t ch, const uint32_t src, const uint32_t dest, const uint32_t len) noexcept;
        bool halDmaChStart(const std::size_t ch, const bool irq_en) noexcept;
        bool halIsDmaChBusy(const std::size_t ch) const noexcept;
        void isrDmaChIntHandler(const std::size_t ch) const noexcept;
        explicit DmaChDriver(DmaChReg *base_register);
};

bool DmaChDriver::halIsDmaChBusy(const std::size_t ch) const noexcept
{
    if((ch >= NUM_CH) || (regs_ == nullptr)) return true;
    return (regs_[ch].CH_STAT & CH_STATE_BUSY) != 0;
}


bool DmaChDriver::halDmaChConfig(const std::size_t ch, uint32_t src, uint32_t dest, uint32_t len) noexcept
{
    if((ch >= NUM_CH) || (src == 0) || (dest == 0) || (regs_ == nullptr) || (len == 0)) return false;
    //Check if HW is busy
    if(halIsDmaChBusy(ch)) return false;

    regs_[ch].SRC_ADDR = src;
    regs_[ch].DEST_ADDR = dest;
    regs_[ch].LEN_ADDR = len;
    return true;
}

bool DmaChDriver::halDmaChStart(const std::size_t ch, const bool irq_en) noexcept
{
    if((ch >= NUM_CH) || (regs_ == nullptr)) return false;

    //Check if HW is busy
    if(halIsDmaChBusy(ch)) return false;

    uint32_t ch_ctrl = CH_CTRL_START;
    if(irq_en == 1)
    {
        ch_ctrl |= CH_CTRL_IRQ_EN;
    }
    regs_[ch].CH_CTRL = ch_ctrl;
    return true;
}

void DmaChDriver::isrDmaChIntHandler(const std::size_t ch) const noexcept
{
    if((ch >= NUM_CH) || (regs_ == nullptr)) return;
    uint32_t isr_done = regs_[ch].INT_STAT;
    if(INT_STAT_DONE & isr_done)
    {
        //clear interrupt
        regs_[ch].INT_CLR = INT_STAT_DONE;
    }
}

DmaChDriver::DmaChDriver(DmaChReg *base_register) : regs_(base_register) {}

int main(void)
{
    static constexpr uint32_t DMA_CH_STAT_IDLE = 0;
    static constexpr uint32_t DMA_CH_STAT_BUSY = 1;
    DmaChReg simulator_reg[DmaChDriver::NUM_CH]{};
    DmaChDriver dma_drv(&simulator_reg[0]);

    uint32_t src = 0x20001000u;
    uint32_t dst = 0x20002000u;
    simulator_reg[0].CH_STAT = DMA_CH_STAT_IDLE;

    if(dma_drv.halDmaChConfig(0, src, dst, 20))
    {
        if(dma_drv.halDmaChStart(0, true))
        {
            simulator_reg[0].CH_STAT = DMA_CH_STAT_BUSY;
            std::cout <<  " DMA CH 0 started CH_CTRL: 0x" << std::hex \
                      << simulator_reg[0].CH_CTRL << std::dec << std::endl;
            std::cout <<  " DMA CH 0 CH_STAT: 0x" << std::hex \
                      << simulator_reg[0].CH_STAT << std::dec << std::endl;           
        }
    }

    //Set ISR bit to call ISR handler
    simulator_reg[0].CH_STAT = DMA_CH_STAT_IDLE;
    simulator_reg[0].INT_STAT = 0x1u;

    dma_drv.isrDmaChIntHandler(0);
    std::cout << "ISR cleared Ch 0, INT_CLR: 0x"
              << std::hex << simulator_reg[0].INT_CLR
              << std::dec << std::endl;
    return 1;
}
