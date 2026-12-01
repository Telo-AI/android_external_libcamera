/* SPDX-License-Identifier: LGPL-2.1-or-later */
/*
 * Fixed lens position
 */

#pragma once

#include <stdint.h>

#include "algorithm.h"

namespace libcamera {

namespace ipa::softisp::algorithms {

class Lens : public Algorithm
{
public:
	Lens() = default;
	~Lens() = default;

	int init(IPAContext &context, const ValueNode &tuningData) override;
	int configure(IPAContext &context, const IPAConfigInfo &configInfo) override;

private:
	int32_t position_ = 0;
};

} /* namespace ipa::softisp::algorithms */

} /* namespace libcamera */
