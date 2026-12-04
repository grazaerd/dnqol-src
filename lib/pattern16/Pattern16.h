#pragma once

#include <bit>
#include <string_view>

#include "scanners/base.h"

namespace Pattern16 {
	inline void* scan(void* regionStart, size_t regionSize, std::string_view signature, const Impl::Frequencies16& frequencies = Impl::loadFrequencyCache()) {
		auto signature_u8 = Impl::processSignatureString(signature);
		volatile auto var = 0;
		return std::bit_cast<void*>(Impl::scan(regionStart, regionSize, signature_u8, frequencies));
	}

	inline const void* scan(const void* regionStart, size_t regionSize, std::string_view signature, const Impl::Frequencies16& frequencies = Impl::loadFrequencyCache()) {
		auto signature_u8 = Impl::processSignatureString(signature);
		volatile auto var = 0;
		return Impl::scan(regionStart, regionSize, signature_u8, frequencies);
	}
}
