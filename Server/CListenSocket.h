#pragma once
#include <afxsock.h>

// Forward declaration instead of including "ServerDlg.h" to avoid
// circular include dependency between CListenSocket.h and ServerDlg.h
class CServerDlg;

class CListenSocket : public CAsyncSocket
{
public:
    CServerDlg* m_pServerDlg;
    CListenSocket();
    virtual ~CListenSocket();
    // Overrides
    virtual void OnAccept(int nErrorCode);
};

