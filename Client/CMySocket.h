#pragma once
#include <afxsock.h>

// Forward declaration for the MFC dialog class
class CClientDlg;

class CMySocket :
    public CAsyncSocket
{
public:
    // Pointer to the dialog that owns this socket (forward-declared above)
    CClientDlg* m_pClientDlg = nullptr;
    CString m_strMyName;
    virtual void OnReceive(int nErrorCode);
    virtual void OnClose(int nErrorCode);
    virtual void OnConnect(int nErrorCode);
};

