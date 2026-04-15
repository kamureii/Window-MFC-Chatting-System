#pragma once
#include <afxsock.h>
class CServerDlg;

class CClientSocket :
    public CAsyncSocket
{
public:
	CServerDlg* m_pServerDlg;
	CString m_strUserName;
	CString m_strBuffer;  // Receive buffer for message framing
    CClientSocket();
    virtual ~CClientSocket();
    virtual void OnReceive(int nErrorCode);
    virtual void OnClose(int nErrorCode);
};

