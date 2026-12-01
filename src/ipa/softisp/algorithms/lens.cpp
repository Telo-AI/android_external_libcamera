/* SPDX-License-Identifier: LGPL-2.1-or-later */
/*
 * Fixed lens position
 */

#include "lens.h"

#include <algorithm>

#include <linux/v4l2-controls.h>

#include <libcamera/base/log.h>

namespace libcamera {

namespace ipa::softisp::algorithms {

LOG_DEFINE_CATEGORY(IPASoftIspLens)

/**
 * \class Lens
 * \brief Hold a focus lens at the position given in the tuning file
 *
 * For modules without autofocus, the tuning file gives the lens position, in
 * the lens driver's own units, that keeps the useful range of distances in
 * focus.
 */

int Lens::init([[maybe_unused]] IPAContext &context, const ValueNode &tuningData)
{
	auto position = tuningData["position"].get<int32_t>();
	if (!position) {
		LOG(IPASoftIspLens, Error) << "Missing 'position' in the tuning file";
		return -EINVAL;
	}

	position_ = *position;
	return 0;
}

int Lens::configure(IPAContext &context, const IPAConfigInfo &configInfo)
{
	const auto it = configInfo.lensControls.find(V4L2_CID_FOCUS_ABSOLUTE);
	if (it == configInfo.lensControls.end()) {
		LOG(IPASoftIspLens, Warning) << "No focus lens, ignoring its position";
		return 0;
	}

	const ControlInfo &info = it->second;
	context.configuration.lens.position =
		std::clamp(position_, info.min().get<int32_t>(), info.max().get<int32_t>());

	return 0;
}

REGISTER_IPA_ALGORITHM(Lens, "Lens")

} /* namespace ipa::softisp::algorithms */

} /* namespace libcamera */
