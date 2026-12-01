#pragma once
#include "board.hpp"
#include <matrix.hpp>
#include <protocol.hpp>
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
	const Frame::Keys& keys() const{ return keys_; }
	bool respond(const Frame& request,Frame& reply) const{
		if(request.kind!=keycore::SplitKind::Poll){ return false; }
		reply=Frame{}; reply.kind=keycore::SplitKind::State; reply.sequence=request.sequence; reply.keys=keys_; return true;
	}
};
}
