/*
 * Copyright (C) 2022 The Android Open Source Project
 *               2024 The LineageOS Project
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <android/binder_to_string.h>
#include <stdint.h>
#include <mutex>
#include <string>

#define LOCKOUT_TIMED_THRESHOLD 5
#define LOCKOUT_TIMED_DURATION 10000
#define LOCKOUT_PERMANENT_THRESHOLD 20

namespace aidl::android::hardware::biometrics::fingerprint {

class LockoutTracker {
  public:
    enum class LockoutMode : int8_t { kNone = 0, kTimed, kPermanent };

    LockoutTracker() = default;

    void reset(bool clearAttemptCounter);
    LockoutMode getMode();
    int64_t getTimedLockoutStart();
    bool clearTimedLockout(int64_t expectedStart);
    void addFailedAttempt();
    int64_t getLockoutTimeLeft();
    inline std::string toString() const {
        std::lock_guard<std::mutex> lock(mMutex);
        std::ostringstream os;
        os << "----- LockoutTracker:: -----" << std::endl;
        os << "LockoutTracker::mFailedCount:" << mFailedCount;
        os << ", LockoutTracker::mCurrentMode:" << (int)mCurrentMode;
        os << std::endl;
        return os.str();
    }

  private:
    mutable std::mutex mMutex;
    int32_t mFailedCount = 0;
    int64_t mLockoutTimedStart = 0;
    LockoutMode mCurrentMode = LockoutMode::kNone;
};

}  // namespace aidl::android::hardware::biometrics::fingerprint
