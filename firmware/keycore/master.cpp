#include "runtime.hpp"
#include "config_session.hpp"
#include "matrix_gpio.hpp"
#include "default_keymap.hpp"
#include <pico/rand.h>
#include <pio_half_duplex.hpp>
#include <bus.hpp>
#include <feature.hpp>
#include <tusb.h>
using namespace keycore;
using namespace ss44;
extern "C" uint8_t ITF_HID_KB;
extern "C" std::uint32_t keycore_usb_generation(void);
extern "C" bool is_busy(void);
namespace {
Keymap map=defaultKeymap();
Master master(map,300,24,60);
MatrixGpio gpio;
// PIO0は上流認証側のWS2812 LEDが使用するため、左右通信をPIO1に分離する。
PioHalfDuplex port(pio1,SplitPin,0,1);
DynamicKeymap dynamic(map.data(),KeyCount,Layers);
Configuration config(dynamic,BoardId);
ConfigFeature feature(config);
ConfigSession session;
bool initialized=false, linkOk=false;
#ifdef SS44_SPLIT_RAW_EVIDENCE
constexpr bool RequestRawEvidence=true;
#else
constexpr bool RequestRawEvidence=false;
#endif
auto& splitBus(){
	static SplitBusMaster<KeysPerSide,PioHalfDuplex> bus(port,KeysPerSide,12,2,8,24,60,get_rand_32(),RequestRawEvidence);
	return bus;
}
// 読取り専用のInfoで入力停止候補を通知する。保存許可そのものではない。
bool inputsIdle(std::uint32_t now){
	return linkOk && !is_busy() && tud_hid_n_ready(ITF_HID_KB) && master.inputsReleased(now,splitBus().remoteRawReleased(now));
}
bool available(){ return initialized && tud_mounted() && !tud_suspended() && ITF_HID_KB!=0xff; }
void resetFeature(){ feature.reset(); }
bool syncSession(){ return session.sync(keycore_usb_generation(),available(),resetFeature); }
}
extern "C" void keycore_keyboard_task(void){
	if(!initialized){ gpio.init(); linkOk=port.init(38400); initialized=true; }
	const auto now=to_ms_since_boot(get_absolute_time());
	gpio.scan(master,now,50);
	if(linkOk){ splitBus().step(now,[](Event e){ master.remote(e); }); }
	master.tick(now);
	syncSession();
	if(!available()){ return; }
	auto& queue=master.reports();
	if(session.connect(available(),resetFeature)){ queue.resync(); }
	if(!syncSession()){ return; }
	const auto* r=queue.front();
	if(r && tud_hid_n_ready(ITF_HID_KB) && tud_hid_n_keyboard_report(ITF_HID_KB,0,r->mods,r->keys.data())){ queue.pop(); }
}
// 設定許可の専用物理入力が未確定のため、この試作では読み取り専用とする。
extern "C" void keycore_config_set(const uint8_t* data,uint16_t size){
	if(!syncSession()){ return; }
	feature.set(data,size,false,inputsIdle(to_ms_since_boot(get_absolute_time())));
	syncSession();
}
extern "C" uint16_t keycore_config_get(uint8_t* data,uint16_t size){
	if(!syncSession()){ return 0; }
	const auto n=feature.get(data,size);
	if(!syncSession()){ return 0; }
	return static_cast<uint16_t>(n);
}
