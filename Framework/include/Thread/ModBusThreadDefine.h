#pragma once
#include <Core/pch.h>

/**
 * @file ModBusThreadDefine.h
 * @brief Central definitions for ModBus threading: ids, zones, policies, and result codes.
 *
 * @details
 *  This header aggregates all **thread-related types** used across the Modbus application.
 *  It provides a single, stable place to define:
 *   - Logical thread identifiers and zone boundaries.
 *   - Helper predicates for validating/inspecting thread ids.
 *   - Stop/destroy result codes and related policy enums.
 *   - Small, header-only utilities that must be visible to all TUs.
 *
 *  Keeping these symbols in one header improves **consistency, discoverability, and ABI stability**,
 *  and avoids circular dependencies between monitors, threads, and services.
 *
 *  ### Typical contents
 *   - `enum class ecModBusThreadId`                     — logical ids + zone sentinels.
 *   - `constexpr` helpers: `isBoundaryThreadId(...)`, `isConcreteThreadId(...)`,
 *     `isValidThreadIdStrict(...)`                      — id validation utilities.
 *   - `enum eDestroyThreadError`                        — outcome codes for stop/destroy paths.
 *   - (Optional) policy/action enums for strategy-based shutdown/rotation decisions.
 *
 *  ### Usage guidelines
 *   - **Include-only header:** do not put heavy inline implementations here; prefer pure
 *     definitions, small `constexpr` helpers, and POD-like enums. Keep compile times low.
 *   - **No Qt object types:** this file should be Qt-lite (no QObject/QThread includes)
 *     to avoid dragging Qt into pure logic units. Forward-declare where needed.
 *   - **Stable wire types:** enums in this header are used across library boundaries.
 *     Avoid frequent renumbering; append new values instead of reordering existing ones.
 *   - **Validation first:** always validate a thread id with `isValidThreadIdStrict(...)`
 *     or at least `isConcreteThreadId(...)` before using it to route work.
 *
 * ### Maintenance notes
 * -Keep this header * *self - contained * *(only standard headers).
 * -Document every enum value; callers make decisions based on these contracts.
 * -When adding new zones / ids, update validation helpersand comments here.
*/

enum class ecModBusThreadId
{
	NONE = -1,
	CORE_ZONE_BEGIN,
	/* Core Thread Zone*/
	MODBUSTHREAD_BACKEND,
	MODBUSTHREAD_TIMER,
	CORE_ZONE_END,
	/*-----------------*/
	SERVICE_ZONE_BEGIN,
	/* Service Thread Zone*/
	SERVICE_ZONE_END,
	/*-----------------*/
	MAX
};

/**
 * @enum eDestroyThreadError
 * @brief Result code for ModBusThreadMonitor::stopThread() policy decisions.
 *
 * This enum reports the outcome of a destroy attempt. It is intentionally small:
 * - `E_OK`            → the thread was stopped (and, if applicable, cleaned up) successfully.
 * - `E_WAIT_TIMED_OUT`→ the monitor requested shutdown (e.g., quit/cancel) but
 *                        `QThread::wait(timeout)` did not complete within the grace period.
 *
 * @note
 *  - `E_WAIT_TIMED_OUT` means the native thread is **not confirmed finished**. Callers should
 *    escalate per policy (e.g., rotate the worker, attempt a forced terminate+short join, or
 *    fail fast and restart the process). Do **not** assume it is safe to free resources the
 *    thread might still touch.
 *  - This enum can be extended with additional error codes (cleanup failure, registry erase
 *    failure, force-join timed out, etc.) as your destroy policy evolves.
*/
enum eDestroyThreadError: uint32_t
{
    /** @brief Destroy succeeded: thread exited within the allotted wait time and cleanup proceeded. */
    E_STOP_OK = 0,

    /**
     * @brief Graceful stop did not finish within the configured timeout.
     *
     * The monitor issued a cooperative shutdown (e.g., cancel/unblock + quit) and then called
     * `wait(timeoutMs)`, which returned `false`. The thread may still be running or blocked.
     * Caller should apply the next escalation step according to policy.
    */
    E_WAIT_TIMED_OUT,

    /**
    * @brief Unexpected failure inside destroyThread().
    *
    * An invariant broke or an unexpected exception/NULL deref was detected while destroying the thread.
    * Treat as critical; prefer a controlled shutdown or restart. Check logs for a detailed reason.
    */
    E_INTERNAL_ERROR,

    /**
     * @brief Event-loop exit was not requested (no `quit()` call issued).
     *
     * The target QThread either doesn’t use an event loop (`run()` without `exec()`), or internal state
     * prevented issuing `quit()`. Destruction must rely on cooperative cancellation/unblocking instead.
    */
    E_QUIT_NOT_CALLED,

    /**
     * @brief Caller attempted to destroy the thread from within the same thread.
     *
     * Calling `wait()` on the current thread would deadlock. The operation is rejected; invoke from a
     * different thread (e.g., the monitor/main thread) or use an asynchronous teardown path.
    */
    E_CALLED_FROM_SAME_THREAD,

    /**
     * @brief Thread was forcefully terminated as part of destruction.
     *
     * `QThread::terminate()` was invoked and a follow-up `wait()` confirmed the thread’s exit.
     * Consider this a success-with-warning: state may be inconsistent. Plan to restart the process
     * and file a P0 bug to remove the need for forced termination.
    */
    E_FORCE_TERMINATED_ISSUED,

    /**
     * @brief Post-stop cleanup failed.
     *
     * The thread exited, but cleanup steps (disconnecting signals, stopping timers, deleting or
     * scheduling `deleteLater()` for registered QObjects, freeing resources) did not complete.
     * Non-fatal for the OS thread, but indicates leaks or dangling state.
    */
    E_CLEANUP_FAILED,

    /**
     * @brief Forceful termination was required but not permitted by policy.
     *
     * The thread did not stop within the grace period and `_force == false` (or policy prohibited force).
     * The destroy operation aborts here so the caller can decide whether to rotate, retry, or escalate.
    */
    E_FORCE_DISABLED,

    /**
     * @brief Forceful termination did not complete within the follow-up join window.
     *
     * After calling `terminate()`, a short `wait()` still timed out; the native thread is not confirmed
     * dead (POSIX cancel might not have hit a cancellation point). Treat as fatal: collect diagnostics and
     * proceed to controlled shutdown/restart.
    */
    E_FORCE_JOIN_TIMED_OUT
};

// Timeout value should wait after QThread::terminate be called (Miliseconds)
#define FORCE_TERMINATE_TIME_OUT 200
#define MODBUS_THREAD_LOOP_DELAY 200

extern bool isBoundaryThreadId(const ecModBusThreadId& _threadId);
