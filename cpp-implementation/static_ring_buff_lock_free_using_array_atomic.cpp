
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <atomic>
#include <array>

//SPSC , use memory release acquire atomic for write, read index. Checks CPU HW atomic supported or not using is_always_lock_free() before defining Lock free ring buffer with no mutex, no lock gaurd

static constexpr std::size_t MAX_PAYLOAD_BUFF_CAP = 1024;
static constexpr std::size_t POOL_SLOTS = 10;

struct PayloadDesc
{
    std::array<std::array<uint8_t, MAX_PAYLOAD_BUFF_CAP>, POOL_SLOTS> payload_buff{};
    std::size_t free_idx;
};

PayloadDesc g_payload_buff;

struct Desc
{
    uint8_t *addr_static_arr = nullptr;
    std::size_t len = 0; 
};

class LockFreeRingBuff 
{
    public:
        static constexpr std::size_t MAX_RING_BUFF_CAP = 16;
        static_assert(std::atomic<std::size_t>::is_always_lock_free, "CPU lacks HW atomic ");
        bool lock_free_push(const Desc& ref_in) noexcept;
        bool lock_free_pop(Desc& ref_out) noexcept;
    private:
        std::atomic<std::size_t> write_idx_{0};
        std::atomic<std::size_t> read_idx_{0};
        std::array<Desc, MAX_RING_BUFF_CAP> ring_buff_;
};


bool LockFreeRingBuff::lock_free_push(const Desc& ref_in) noexcept
{
    //push owns write_idx (relaxed/released), only read read_idx (acquired)
    std::size_t w = write_idx_.load(std::memory_order_relaxed);
    std::size_t next_w = (w + 1) % MAX_RING_BUFF_CAP;

    std::size_t r = read_idx_.load(std::memory_order_acquire);
    if (next_w == r) return false; //buffer full

    ring_buff_[w] = ref_in;
    write_idx_.store(next_w, std::memory_order_release);

    return true;
}

bool LockFreeRingBuff::lock_free_pop(Desc& ref_out) noexcept
{
    //Check empty, consumer owns read idx (relaxed/released), only read write_idx (acquired)
    const std::size_t r = read_idx_.load(std::memory_order_relaxed);
    std::size_t w = write_idx_.load(std::memory_order_acquire);
    if(w == r) return false;

    ref_out = ring_buff_[r];
    read_idx_.store((r+1)%MAX_RING_BUFF_CAP, std::memory_order_release);
    return true;
}

int main ()
{
    LockFreeRingBuff lock_free_ring_buff;
    Desc push_in;
    std::size_t len = 16;
    // no enough space for tha payload in g_payload_buf
    if(MAX_PAYLOAD_BUFF_CAP < (g_payload_buff.free_idx + len)) return -1;

    g_payload_buff.payload_buff[0][g_payload_buff.free_idx] = 0XAA;
    push_in.addr_static_arr = &g_payload_buff.payload_buff[0][g_payload_buff.free_idx];
    push_in.len = len;
    g_payload_buff.free_idx += push_in.len;

    lock_free_ring_buff.lock_free_push(push_in);

    Desc pop_out;
    if(lock_free_ring_buff.lock_free_pop(pop_out))
    {
        std::cout << "Pop Desc Addr: 0x" << std::hex << (int*)pop_out.addr_static_arr << std::dec << std::endl;
        std::cout << "Pop Desc len " << pop_out.len << std::endl;
    }
}
