#pragma once
#include<Core/pch.h>

namespace CoMod
{
	namespace Algorithm
	{
		namespace Common
		{
			double stringToNumber(const std::string&);
			std::vector<std::string> spitString(const std::string&, const char&);
			void replaceSubString(std::string&, const std::string&, const std::string&);

			// This function is used for linear-gradient degree
			std::string angleToCoordinate(const std::string&);
		}

		namespace Timer
		{
			/**
            * @brief Generate a unique temporary timer id (with optional reuse).
            *
            * @details
            *  Allocation follows two paths:
            *   1) **Reuse path:** If @c qReusedId is not empty, returns its front element and
            *      pops it (FIFO), recycling ids previously released by timers.
            *   2) **New-id path:** Otherwise, mints a new id as @c (nId + _nBaseId), where
            *      @c nId is a function-local static counter that **starts at 1** and increases
            *      monotonically on each allocation. This places temporary ids in a disjoint
            *      numeric range above (or offset from) the permanent id space defined by
            *      the caller via @p _nBaseId (e.g., @c static_cast<int32_t>(ecModBusTimerId::MAX)).
            *
            *  The function guards its critical section with @c m_generateIdLock to prevent
            *  data races when called from multiple threads.
            *
            * @param[in] _nBaseId
            *    The base/offset applied to the monotonically increasing counter to ensure that
            *    newly minted temporary ids do not collide with permanent ids. Typical usage is
            *    to pass the maximum enum value of the permanent id space (e.g., @c MAX).
            *
            * @return int32_t
            *    A unique temporary timer id, either recycled from @c qReusedId or newly
            *    minted as @c _nBaseId + nId (with @c nId starting at 1).
            *
            * @complexity
            *    O(1) for both the reuse and new-id paths.
            *
            * @thread-safety
            *    Thread-safe. Internal synchronization is provided via @c m_generateIdLock.
            *    Any code that returns ids back to @c qReusedId must use the same lock.
            *
            * @invariants
            *    - New ids are strictly greater than @c _nBaseId (first new id = @c _nBaseId + 1).
            *    - At most one active timer instance holds a given id.
            *
            * @overflow
            *    If the process runs long enough, the 32-bit counter could wrap. If this is a concern,
            *    consider switching @c nId to 64-bit or adding wraparound detection/handling.
            */
            int32_t generateTemporaryTimerId(const int32_t&);
            void enqueueTimerId(const int32_t&);
			extern std::mutex generateIdLock;
			extern std::queue<int32_t> qReusedId;
		}
	}
}