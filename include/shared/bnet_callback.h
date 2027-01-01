#pragma once
// bnet's objects that carry an answer of the server back to the caller
// (src: PC_PDB_2019: bases, members, virtual functions in their order; of the methods, those that the source uses).
#include "f4_common.h"
#include "shared/bnet_types.h"

namespace bnet {
class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

private:
    static const size_t ERROR_MESSAGE_SIZE = 512;    // value from the type of the members

    int m_status;                                                                                       // 0x000
    int m_code;                                                                                         // 0x004
    _impl::FixedString<ERROR_MESSAGE_SIZE, false, false, _impl::StdAllocator<char> > m_serverMessage;            // 0x008
    _impl::FixedString<ERROR_MESSAGE_SIZE, false, false, _impl::StdAllocator<char> > m_additionalInformation;    // 0x218
};

class BaseCallback
{
public:
    BaseCallback() {}
    virtual ~BaseCallback() {}
    virtual void Call() = 0;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;
    virtual BNetError GetError() const;
};

// Holds the answer until Call() hands it over.
template <class DataType, class StatusType> class Callback : public BaseCallback
{
public:
    typedef DataType Data;
    typedef StatusType Status;

    Callback() : m_operationId(static_cast<unsigned __int64>(-1)), m_dataSet(false), m_error(BNetError::Success) {}
    virtual ~Callback() {}
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual BNetError GetError() const;
    virtual UniquePtr<Callback> Clone() const = 0;
    virtual UniquePtr<Callback> MakePtr();

    void SetOperationId(unsigned __int64 auiOperationId) { m_operationId = auiOperationId; }
    void SetStatus(const Status& arStatus);
    void SetError(BNetError aError) { m_error = aError; }
    template <class Value> void SetData(Value&& aData)
    {
        m_dataSet = true;
        m_data = std::forward<Value>(aData);
    }

protected:
    unsigned __int64 m_operationId;    // 0x8
    bool m_dataSet;                    // 0x10
    Data m_data;                       // 0x18
    BNetError m_error;
    Status m_status;
};

// Calls a member function of an object.
template <class CallbackType, class Listener> class CallbackBind : public CallbackType
{
public:
    typedef void (Listener::*Function)(unsigned __int64 auiOperationId, typename CallbackType::Data&& aData, BNetError aError,
        const typename CallbackType::Status& arStatus);

    CallbackBind(Listener& arListener, Function aFunction) : m_listener(&arListener), m_fct(aFunction) {}

    virtual void Call();
    virtual UniquePtr<CallbackType> Clone() const;

private:
    Listener* m_listener;
    Function m_fct;
};

// Calls a function object.
template <class CallbackType, class Function> class CallbackWrapper : public CallbackType
{
public:
    explicit CallbackWrapper(Function&& aFunction) : m_fct(std::move(aFunction)) {}

    virtual void Call();
    virtual UniquePtr<CallbackType> Clone() const;
    virtual UniquePtr<CallbackType> MakePtr();

private:
    Function m_fct;
};

template <class CallbackType, class Function> CallbackWrapper<CallbackType, Function> MakeCallback(Function&& aFunction)
{
    return CallbackWrapper<CallbackType, Function>(std::forward<Function>(aFunction));
}
}   // namespace bnet
