#pragma once
struct Unused{
};

template<typename DERIVED,typename CHECK = GrGpuResource>
class GrIORef : public SkNoncopyable {
public:
    enum class LastRemovedRef {
        kMainRef,
        kCommandBufferUsage,
    };

    bool unique() const { return fRefCnt == 1; }

    void ref() const {
        (void)fRefCnt.fetch_add(+1, std::memory_order_relaxed);
    }

    void unref() const {
        tryMigrate(const_cast<DERIVED*>(static_cast<const DERIVED*>(this)));
    }

    void  addCommandBufferUsage() const {
        (void) fCommandBufferUsageCnt.fetch_add(+1, std::memory_order_relaxed);
    }

    void removeCommandBufferUsage() const {
        tryMigrate2(const_cast<DERIVED*>(static_cast<const DERIVED*>(this)));
    }

#if GR_TEST_UTILS
    int32_t testingOnly_getRefCnt() const { return this->getRefCnt(); }
#endif

    void _unref() const {
        if (1 == fRefCnt.fetch_add(-1, std::memory_order_acq_rel)){
            this->notifyWillBeZero(LastRemovedRef::kMainRef);
    }
}

    void _removeCommandBufferUsage() const {
        if (1 == fCommandBufferUsageCnt.fetch_add(-1, std::memory_order_acq_rel)) {
            this->notifyWillBeZero(LastRemovedRef::kCommandBufferUsage);
    }
}

protected:
    GrIORef() : fRefCnt(1), fCommandBufferUsageCnt(0)
    {}

    bool internalHasRef() const {
        return SkToBool(this->getRefCnt());
    }

    bool internalHasNoCommandBufferUsages() const {
        return SkToBool(this->hasNoCommandBufferUsages());
    }

    void addInitialRef() const {
        SkASSERT(fRefCnt >= 0);
        (void)fRefCnt.fetch_add(+1, std::memory_order_relaxed);
    }

private:
    void notifyWillBeZero(LastRemovedRef removedRef) const {
        static_cast<const DERIVED*>(this)->notifyARefCntIsZero(removedRef);
    }

    int32_t getRefCnt() const {
        return fRefCnt.load(std::memory_order_relaxed);
    }

    bool hasNoCommandBufferUsages() const {
        return 0 == fCommandBufferUsageCnt.load(std::memory_order_acquire);
    }

    mutable std::atomic<int32_t> fRefCnt;
    mutable std::atomic<int32_t> fCommandBufferUsageCnt;
};