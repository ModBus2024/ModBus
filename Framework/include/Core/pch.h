#pragma once

// CXX Standard Libraries

/*
   The operating system, must be one of: (Q_OS_x)

	 DARWIN   - Any Darwin system (macOS, iOS, watchOS, tvOS)
	 MACOS    - macOS
	 IOS      - iOS
	 WATCHOS  - watchOS
	 TVOS     - tvOS
	 WIN32    - Win32 (Windows 2000/XP/Vista/7 and Windows Server 2003/2008)
	 CYGWIN   - Cygwin
	 SOLARIS  - Sun Solaris
	 HPUX     - HP-UX
	 LINUX    - Linux [has variants]
	 FREEBSD  - FreeBSD [has variants]
	 NETBSD   - NetBSD
	 OPENBSD  - OpenBSD
	 INTERIX  - Interix
	 AIX      - AIX
	 HURD     - GNU Hurd
	 QNX      - QNX [has variants]
	 QNX6     - QNX RTP 6.1
	 LYNX     - LynxOS
	 BSD4     - Any BSD 4.4 system
	 UNIX     - Any UNIX BSD/SYSV system
	 ANDROID  - Android platform
	 HAIKU    - Haiku
	 WEBOS    - LG WebOS
	 WASM     - WebAssembly

   The following operating systems have variants:
	 LINUX    - both Q_OS_LINUX and Q_OS_ANDROID are defined when building for Android
			  - only Q_OS_LINUX is defined if building for other Linux systems
	 MACOS    - both Q_OS_BSD4 and Q_OS_IOS are defined when building for iOS
			  - both Q_OS_BSD4 and Q_OS_MACOS are defined when building for macOS
	 FREEBSD  - Q_OS_FREEBSD is defined only when building for FreeBSD with a BSD userland
			  - Q_OS_FREEBSD_KERNEL is always defined on FreeBSD, even if the userland is from GNU
*/
#if defined(Q_OS_WIN)
	#include <Windows.h>
#elif defined(Q_OS_LINUX) || defined(Q_OS_ANDROID)
	#include <unistd.h>
	#include <sys/syscall.h>
#elif defined(Q_OS_MAC)
	#include <pthread.h>
#endif

#include<iostream>
#include<string>
#include<sstream>
#include<cassert>
#include<functional>
#include<random>
#include<thread>
#include<mutex>
#include<chrono>
#include<memory>
#include<algorithm>
#include<limits>
#include<fstream>
#include<math.h>
#include<regex>
#include<exception>

// CXX container
#include<vector>
#include<list>
#include<stack>
#include<queue>
#include<deque>
#include<set>
#include<unordered_set>	
#include<bitset>
#include<map>
#include<unordered_map>

// Qt framework

// QtQuick include
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include<QApplication>
#include<QGraphicsEffect>
#include<QGraphicsRotation>
#include<QMatrix4x4>
#include<QDebug>
#include<QMainWindow>
#include<QDir>
#include<QPainter>
#include<QPen>
#include<QFile>
#include<QFrame>
#include<QPushButton>
#include<QTextStream>
#include<QGraphicsBlurEffect>
#include<QRegularExpression>
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QGridLayout>
#include<QFormLayout>
#include <QAbstractListModel>

// Qt Events
#include<QEventLoop>
#include<QKeyEvent>
#include<QMouseEvent>

//Function libraries
#include<stdio.h>
#include<stdarg.h>
#include<vadefs.h>
#include<corecrt.h>
#include<corecrt_wstdio.h>


// Dynamic libraries build macro (This macro should only used in Framework's module)
#if _ON_FRAMEWORK
	#if _DYNAMIC_BUILD
		#ifdef _MSC_VER
			#define MOD_API __declspec(dllexport)
		#else
			#define MOD_API __attribute__((visibility("default")))
		#endif
	#else
		#define MOD_API
	#endif
#else
	#if _DYNAMIC_IMPORT
		#ifdef _MSC_VER
			#define MOD_API __declspec(dllimport)
		#else
			#define MOD_API
		#endif
	#else
		#define MOD_API
	#endif
#endif

// Runtime assert macro
#define MOD_ASSERT assert

// Static assert macro
#if defined(__clang__) || defined(__gcc__)
	#define MOD_STATIC_ASSERT _Static_assert
#else
	#define MOD_STATIC_ASSERT static_assert
#endif

// Inline macro
#if defined(__clang__) || defined(__gcc__)
	#define MOD_FORCE_INLINE __attribute__((always_inline)) inline
	#define MOD_NOINLINE __attribute__((noinline))
#elif defined(_MSC_VER)
	#define MOD_FORCE_INLINE __forceinline
	#define MOD_NOINLINE __declspec((noinline))
#else
	#define MOD_FORCE_INLINE inline
	#define MOD_NOINLINE
#endif

// Free memory macro
#define MOD_FREE_MEMORY(memory) if(memory) {delete memory; memory = nullptr;}
#define MOD_FREE_MEMORY_ARR(arrMemories) \
	for (auto mem : arrMemories) \
	{\
		MOD_FREE_MEMORY(mem) \
	}

// Bit macro
#define BIT(x) (1 << x)
