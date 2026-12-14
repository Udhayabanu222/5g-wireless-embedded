#include <cstddef>
#include <cstdint>
#include <iostream>
#include <sys/types.h>
#include <vector>
#include <array>
#include <optional>

constexpr size_t MAX_HARQ_PROCESS = 16;
constexpr std::array<uint8_t, 4> ARR_RV_SEQ = {0, 2, 3, 1};
constexpr uint8_t MAC_RETX_ALLOWED_PER_HARQ = 3;


enum class HarqState {IDLE, WAIT_ACK, RETX_PND};

struct HarqProc {
  uint8_t harq_id;
  HarqState state;
  uint8_t ndi;
  uint8_t rv;
  uint8_t retx_cnt;
  uint8_t mcs;
  std::vector<uint8_t> vec_tb_payload;
};

class UeHarqManager {
  private:
    uint16_t rnti_;
    std::array<HarqProc, MAX_HARQ_PROCESS> arr_harq_proc_;
  
  public:
     UeHarqManager() = default;
     UeHarqManager(const UeHarqManager& ref) = default;
     UeHarqManager(UeHarqManager&& ref) noexcept = default;
     ~UeHarqManager() = default;

     //parameter ctor
     UeHarqManager(uint16_t rnti, size_t max_tb_size) \
         : rnti_(rnti) {
           for(uint8_t i = 0; i < MAX_HARQ_PROCESS; ++i)
           {
             arr_harq_proc_[i].harq_id = static_cast<uint8_t>(i);
             arr_harq_proc_[i].ndi = 0;
             arr_harq_proc_[i].rv = 0;
             arr_harq_proc_[i].retx_cnt = 0;
             arr_harq_proc_[i].mcs = 0;
             arr_harq_proc_[i].state = HarqState::IDLE;
             arr_harq_proc_[i].vec_tb_payload.reserve(max_tb_size);
           }
         }
      std::optional<bool> isHarqProcIdle(uint8_t harq_id)
      {
        if(harq_id >= MAX_HARQ_PROCESS) return std::nullopt;
        if(arr_harq_proc_[harq_id].state == HarqState::IDLE) return true;
        return false;
      }

      std::optional<uint8_t> allocateNewTx(uint8_t mcs, const auto & vec_ref) {
        std::cout << "Allocate new tx" << std::endl;
        uint8_t harq_id = 0; 
        while(harq_id < MAX_HARQ_PROCESS)
        {
          if(arr_harq_proc_[harq_id].state == HarqState::IDLE){
            break;//Found 1st IDL process ID
          }
          ++harq_id;
        }
        if(harq_id >= MAX_HARQ_PROCESS) return std::nullopt; //None is free/IDLE
        arr_harq_proc_[harq_id].mcs = mcs;
        arr_harq_proc_[harq_id].ndi ^= 1; //togle
        arr_harq_proc_[harq_id].retx_cnt = 0;
        arr_harq_proc_[harq_id].rv = ARR_RV_SEQ[0];
        arr_harq_proc_[harq_id].state = HarqState::WAIT_ACK;
        arr_harq_proc_[harq_id].vec_tb_payload = vec_ref;// vector STL takes care of deep heap copy 
        //Config timer HW with current slot+k1+margin slot pipelin, passing slot time, and harq id;
        return harq_id;

      }

      bool onHarqFeedback(uint8_t harq_id, bool is_ack){
        std::cout << "on Harq Feedback ACK/NACK " << is_ack << std::endl;
        if(harq_id >= MAX_HARQ_PROCESS) return false; //Out of range
        HarqProc& h_ref = arr_harq_proc_[harq_id];
        if(h_ref.state != HarqState::WAIT_ACK) return false;
        if (is_ack == true) //ACK
        {
          
          h_ref.vec_tb_payload.clear();
          h_ref.mcs = 0;
          h_ref.state = HarqState::IDLE;
          h_ref.retx_cnt = 0;
          h_ref.rv = 0;
             std::cout <<  " Suceed ACK : MCS " << (int)h_ref.mcs << " State " << static_cast<int>(h_ref.state) << " RETX CNT " << (int)h_ref.retx_cnt << " NDI " << (int)h_ref.ndi \
                  << " RV " << (int)h_ref.rv << std::endl;
          return true;
        }
        else{
          //either from UE or from gNB timer expiry ISR called this method with harq id
          h_ref.ndi ^= 0;// untoggle on NACK
          if(h_ref.retx_cnt >= MAC_RETX_ALLOWED_PER_HARQ)
          {
            h_ref.retx_cnt = 0;
            h_ref.vec_tb_payload.clear();
            h_ref.state = HarqState::IDLE;
             std::cout <<  "MAX RETX FAILED report to RLC MCS " << (int)h_ref.mcs << " State " << static_cast<int>(h_ref.state) << " RETX CNT " << (int)h_ref.retx_cnt << " NDI " << (int)h_ref.ndi \
                  << " RV " << (int)h_ref.rv << std::endl;
            //What to have in case of 4 retx failer for NDI? untoggle?// should report this tx failure to MAC scheduler rigth?
            return false;
          }
          else{

            h_ref.rv = ARR_RV_SEQ[arr_harq_proc_[harq_id].retx_cnt];
            h_ref.state = HarqState::RETX_PND;
             std::cout <<  " Rx NACK on feedback: MCS " << (int)h_ref.mcs << " State " << static_cast<int>(h_ref.state) << " RETX CNT " << (int)h_ref.retx_cnt << " NDI " << (int)h_ref.ndi \
                  << " RV " << (int)h_ref.rv << std::endl;
            return true;
          }          
        }

      }
      bool scheduleReTx(uint8_t harq_id){
        std::cout << "SCHEDULE RETX " << std::endl;
        if(harq_id >= MAX_HARQ_PROCESS) return false; //Out of range
        HarqProc& h_ref = arr_harq_proc_[harq_id];
        if(h_ref.state != HarqState::RETX_PND) return false;
        if(h_ref.retx_cnt >= MAC_RETX_ALLOWED_PER_HARQ)
        {
            h_ref.retx_cnt = 0;
            h_ref.vec_tb_payload.clear();
            h_ref.state = HarqState::IDLE;
            //What to have in case of 4 retx failer for NDI? untoggle?// should report this tx failure to MAC scheduler rigth?
             std::cout <<  " MAX RETX FAILED report to RLC : MCS " << (int)h_ref.mcs << " State " << static_cast<int>(h_ref.state) << " RETX CNT " << (int)h_ref.retx_cnt << " NDI " << (int)h_ref.ndi \
                  << " RV " << (int)h_ref.rv << std::endl;
            return false;
        }
        else{
            ++h_ref.retx_cnt;
            h_ref.rv = ARR_RV_SEQ[h_ref.retx_cnt];
            std::cout << "MOve data to PHY via FAPI vec_tb.data(), vec_tb.size() for RETX" << std::endl;
            //h_ref.vec_tb_payload.data(); //what is the rigth way to pass?
            h_ref.state = HarqState::WAIT_ACK;
             std::cout <<  " MCS " << (int)h_ref.mcs << " State " << static_cast<int>(h_ref.state) << " RETX CNT " << (int)h_ref.retx_cnt << " NDI " << (int)h_ref.ndi \
                  << " RV " << (int)h_ref.rv << std::endl;
            return true;
        }

      }

      void printHarqProc(uint8_t harq_idx){
        if(harq_idx >= MAX_HARQ_PROCESS) return;
        HarqProc &r = arr_harq_proc_[harq_idx];
        std::cout << " Harq ID " << (int)harq_idx <<std::endl;
        std::cout << " MCS " << (int)r.mcs << " State " << static_cast<int>(r.state)  << std::endl;
        std::cout << " RETX CNT " << (int)r.retx_cnt << " NDI " << (int)r.ndi \
                  << " RV " << (int)r.rv << std::endl;
      }
};

int main(void)
{
  UeHarqManager mngr(0x4601, 1024);
  const std::vector<uint8_t> l_vec_tb_payload (512);
  mngr.printHarqProc(0);
  std::optional<uint8_t> opt_id = mngr.allocateNewTx(0x2, l_vec_tb_payload);
  if(!opt_id.has_value()) { std::cout << "NO FREE HARQ" << std::endl; return -1; }

  uint8_t l_harq_id = opt_id.value();
  mngr.printHarqProc(l_harq_id);

  mngr.onHarqFeedback(l_harq_id, false);
  mngr.scheduleReTx(l_harq_id);
  mngr.onHarqFeedback(l_harq_id, false);
  mngr.scheduleReTx(l_harq_id);
  mngr.onHarqFeedback(l_harq_id, false);
  mngr.scheduleReTx(l_harq_id);
  mngr.onHarqFeedback(l_harq_id, true);
  mngr.printHarqProc(l_harq_id);

}
