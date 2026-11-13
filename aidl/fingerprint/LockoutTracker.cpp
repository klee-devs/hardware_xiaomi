/*
 * Copyright (C) 2022 The Android Open Source Project
 *               2024 The LineageOS Project
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "LockoutTracker.h"
#include <fingerprint.sysprop.h>
#include "Fingerprint.h"
#include "util/Util.h"

using namespace ::android::fingerprint::xiaomi;

namespace aidl::android::hardware::biometrics::fingerprint {

void LockoutTracker::reset(bool clearAttemptCounter) {
    std::lock_guard<std::mutex> lock(mMutex);
    if (clearAttemptCounter) {
        mFailedCount = 0;
    }
    mLockoutTimedStart = 0;
    mCurrentMode = LockoutMode::kNone;
}

void LockoutTracker::addFailedAttempt() {
    std::lock_guard<std::mutex> lock(mMutex);
    mFailedCount++;
    if (mFailedCount >= LOCKOUT_PERMANENT_THRESHOLD) {
        mCurrentMode = LockoutMode::kPermanent;
    } else if (mFailedCount >= LOCKOUT_TIMED_THRESHOLD) {
        if (mCurrentMode == LockoutMode::kNone) {
            mCurrentMode = LockoutMode::kTimed;
            mLockoutTimedStart = Util::getSystemNanoTime();
        }
    }
}

LockoutTracker::LockoutMode LockoutTracker::getMode() {
    std::lock_guard<std::mutex> lock(mMutex);
    if (mCurrentMode == LockoutMode::kTimed) {
        if (Util::hasElapsed(mLockoutTimedStart, LOCKOUT_TIMED_DURATION)) {
            mCurrentMode = LockoutMode::kNone;
            mLockoutTimedStart = 0;
        }
    }

    return mCurrentMode;
}

int64_t LockoutTracker::getTimedLockoutStart() {
    std::lock_guard<std::mutex> lock(mMutex);
    return mCurrentMode == LockoutMode::kTimed ? mLockoutTimedStart : 0;
}

bool LockoutTracker::clearTimedLockout(int64_t expectedStart) {
    std::lock_guard<std::mutex> lock(mMutex);
    if (mCurrentMode != LockoutMode::kTimed || mLockoutTimedStart != expectedStart) return false;

    mCurrentMode = LockoutMode::kNone;
    mLockoutTimedStart = 0;
    return true;
}

int64_t LockoutTracker::getLockoutTimeLeft() {
    std::lock_guard<std::mutex> lock(mMutex);
    int64_t res = 0;

    if (mLockoutTimedStart > 0) {
        auto now = Util::getSystemNanoTime();
        auto elapsed = (now - mLockoutTimedStart) / 1000000LL;
        res = LOCKOUT_TIMED_DURATION - elapsed;
        LOG(INFO) << "elapsed=" << elapsed << " now = " << now
                  << " mLockoutTimedStart=" << mLockoutTimedStart << " res=" << res;
    }

    return res;
}

}  // namespace aidl::android::hardware::biometrics::fingerprint
