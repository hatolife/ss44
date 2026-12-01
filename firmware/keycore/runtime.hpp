#pragma once
#include "board.hpp"
#include <matrix.hpp>
#include <protocol.hpp>
#include <layer_tap.hpp>
#include <keyboard_hid.hpp>
namespace ss44 {
using Frame=keycore::SplitFrame<KeysPerSide>;
class Slave {
	std::array<keycore::Debounce,KeysPerSide> debounce_{};
	keycore::Matrix matrix_{MatrixMap.data(),debounce_.data(),Rows,Cols,KeysPerSide};
	Frame::Keys keys_{};
public:
	Slave()=default;
	Slave(const Slave&)=delete;
	Slave& operator=(const Slave&)=delete;
	template<class Select,class Read,class End> void scan(std::uint32_t now,std::uint32_t delay,Select select,Read read,End end){
		matrix_.scan(now,delay,select,read,end,[&](keycore::Event e){ keys_[e.key]=e.down; });
	}
	bool respond(const Frame& request,Frame& reply) const{
		if(request.kind!=keycore::SplitKind::Poll){ return false; }
		reply=Frame{}; reply.kind=keycore::SplitKind::State; reply.sequence=request.sequence; reply.keys=keys_; return true;
	}
};
class Master {
	struct Resolve { Master* self; keycore::Action operator()(std::size_t i) const{ return self->layers_.resolve(i); } };
	struct Emit { Master* self; void operator()(keycore::Action a,bool down) const{ self->layers_.hold(a.layer,down); self->hid_.apply(a,down); self->reports_.push(self->hid_.report()); } };
	std::array<keycore::Debounce,KeysPerSide> debounce_{};
	keycore::Matrix matrix_{MatrixMap.data(),debounce_.data(),Rows,Cols,KeysPerSide};
	std::array<keycore::TapState,KeyCount> states_{};
	keycore::LayerMap layers_;
	keycore::Hid hid_;
	keycore::ReportQueue reports_;
	keycore::TapHold<Resolve,Emit> engine_;
	keycore::SplitMaster<KeysPerSide> link_;
public:
	Master(const std::array<keycore::Action,KeyCount*Layers>& map,std::uint32_t tappingTerm,std::uint32_t replyTimeout,std::uint32_t linkTimeout):layers_(map.data(),KeyCount,Layers),engine_(states_.data(),KeyCount,tappingTerm,Resolve{this},Emit{this}),link_(KeysPerSide,replyTimeout,linkTimeout){}
	Master(const Master&)=delete;
	Master& operator=(const Master&)=delete;
	template<class Select,class Read,class End> void scan(std::uint32_t now,std::uint32_t delay,Select select,Read read,End end){
		matrix_.scan(now,delay,select,read,end,[&](keycore::Event e){ engine_.event(e); });
	}
	bool poll(std::uint32_t now,Frame& request){ return link_.poll(now,request); }
	bool receive(const Frame& frame,std::uint32_t now){ return link_.receive(frame,now,[&](keycore::Event e){ engine_.event(e); }); }
	void tick(std::uint32_t now){ link_.tick(now,[&](keycore::Event e){ engine_.event(e); }); engine_.tick(now); }
	keycore::Report report() const{ return hid_.report(); }
	keycore::ReportQueue& reports(){ return reports_; }
};
}
