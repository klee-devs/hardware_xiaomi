/*
 * Copyright (C) 2024 The LineageOS Project
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "CancellationSignal.h"

namespace aidl::android::hardware::biometrics::fingerprint {

CancellationSignal::CancellationSignal(std::weak_ptr<Session> session) : mSession(session) {}

ndk::ScopedAStatus CancellationSignal::cancel() {
    if (const auto session = mSession.lock()) return session->cancel();
    return ndk::ScopedAStatus::ok();
}

}  // namespace aidl::android::hardware::biometrics::fingerprint
