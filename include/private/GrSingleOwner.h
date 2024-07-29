/*
 * Copyright 2016 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#ifndef GrSingleOwner_DEFINED
#define GrSingleOwner_DEFINED

#include "include/core/SkTypes.h"

#define  SKIA_OHOS_SINGLE_OWNER
#if defined(SK_DEBUG) ||defined(SKIA_OHOS_SINGLE_OWNER)

#include "include/private/SkMutex.h"
#include "include/private/SkThreadID.h"

#ifdef SKIA_OHOS_SINGLE_OWNER
#include <thread>
#include <string>
#include <sstream>
#include "dfx_dump_catcher.h"
#include "hitrace_meter.h"

#define SkASSERTF_SO(cond, fmt, ...) static_cast<void>( (cond) ? (void)0 : [&]{            \
                                      OhosErrorLog(fmt"\n", ##__VA_ARGS__);                 \
                                      SK_ABORT("Ohos Single Owner Assert Cond(%s)", #cond); \
                                   }() )
#endif

#define GR_ASSERT_SINGLE_OWNER(obj) \
    GrSingleOwner::AutoEnforce debug_SingleOwner(obj, __FILE__, __LINE__);

// This is a debug tool to verify an object is only being used from one thread at a time.
class GrSingleOwner {
public:
     GrSingleOwner() : fOwner(kIllegalThreadID), fReentranceCount(0) {}

     struct AutoEnforce {
         AutoEnforce(GrSingleOwner* so, const char* file, int line)
                : fFile(file), fLine(line), fSO(so) {
             fSO->enter(file, line);
         }
         ~AutoEnforce() { fSO->exit(fFile, fLine); }

         const char* fFile;
         int fLine;
         GrSingleOwner* fSO;
     };

private:
     void enter(const char* file, int line) {
         SkAutoMutexExclusive lock(fMutex);
         SkThreadID self = SkGetThreadID();
#ifndef SKIA_OHOS_SINGLE_OWNER
         SkASSERTF(fOwner == self || fOwner == kIllegalThreadID, "%s:%d Single owner failure.",
                   file, line);
         fReentranceCount++;
         fOwner = self;
#else
        bool assertCheck = (fOwner == self || fOwner == kIllegalThreadID);
        if (!assertCheck) {
            OhosErrorLog("\n\n\n\n ========== BackTrace  Start ==========");
            PrintBackTrace(getpid(),gettid(),"now");
            PrintBackTrace(ownerPid,ownerTid,"owner");
            OhosErrorLog("========== BackTrace End ========== occur file:%s line:%d lastfile:%s lastline:%d\n\n\n\n",
                file, line, lastfile.c_str(), lastline);
            fReentranceCount = 0;
            fOwner = kIllegalThreadID;
            ownerPid = 0;
            ownerTid = 0;
            lastfile = "";
            lastline = -1;
            abort();
        } else {
           fReentranceCount++;
           fOwner = self;
           ownerPid = getpid();
           ownerTid = gettid();
           lastfile = file;
           lastline = line;
        }
#endif
     }

     void exit(const char* file, int line) {
         SkAutoMutexExclusive lock(fMutex);
#ifndef SKIA_OHOS_SINGLE_OWNER
         SkASSERTF(fOwner == SkGetThreadID(), "%s:%d Single owner failure.", file, line);
         fReentranceCount--;
         if (fReentranceCount == 0) {
             fOwner = kIllegalThreadID;
         }
#else
         SkThreadID self = SkGetThreadID();
         fReentranceCount--;
         bool assertCheck = (fOwner == self || fOwner == kIllegalThreadID);
         if (!assertCheck) {
          OhosErrorLog("\n\n\n\n ========== BackTrace  Start ==========");
          PrintBackTrace(getpid(),gettid(),"now");
          PrintBackTrace(ownerPid,ownerTid,"owner");
          OhosErrorLog("========= BackTrace End ========== occur file:%s line:%d lastfile:%s lastline:%d\n\n\n\n",
            file,line,lastfile.c_str(),lastline);
          abort();
       }
        if (fReentranceCount <= 0) {
            fReentranceCount = 0;
            fOwner = kIllegalThreadID;
            ownerPid = 0;
            ownerTid = 0;
            lastfile = "";
            lastline = -1;
        }
#endif
     }
#ifdef SKIA_OHOS_SINGLE_OWNER
    void PrintBackTrace(pid_t pid, pid_t tid, std::string info)
    {
        OHOS::HiviewDFX::DfxDumpCatcher dumplog;
        std::string msg = "";
        bool result = dumplog.DumpCatch(pid, tid, msg);
        if (result) {
            std::vector<std::string> out;
            std::stringstream ss(msg);
            std::string s;
            while(std::getline(ss, s, '\n')){
                out.push_back(s);
            }

            OhosErrorLog(" ======== tid:%d", tid);
            for(auto const& line: out){
                OhosErrorLog(" callstack %s", line.c_str());
            }
        }
    }
    std::string lastfile;
    int lastline;
    pid_t ownerPid SK_GUARDED_BY(fMutex);
    pid_t ownerTid SK_GUARDED_BY(fMutex);
#endif
     SkMutex fMutex;
     SkThreadID fOwner    SK_GUARDED_BY(fMutex);
     int fReentranceCount SK_GUARDED_BY(fMutex);
};
#else
#define GR_ASSERT_SINGLE_OWNER(obj)
class GrSingleOwner {}; // Provide a no-op implementation so we can pass pointers to constructors
#endif

#endif
