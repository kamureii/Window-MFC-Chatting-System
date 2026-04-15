#include "pch.h"
#include "CMySocket.h"
// Include the dialog header so the CClientDlg type is complete when used here
#include "ClientDlg.h"

void CMySocket::OnConnect(int nErrorCode)
{
	// Notify dialog about connect completion
    if (nErrorCode == 0) {
		CString loginCmd = _T("LOGIN|") + m_strMyName;
		CStringA asciiCmd(loginCmd);
		Send((LPCSTR)asciiCmd, asciiCmd.GetLength());
	}
	else {
		if (m_pClientDlg != nullptr) {
			CString err;
			err.Format(_T("Connection error: %d"), nErrorCode);
			m_pClientDlg->PrintMessage(err);
		}
	}
	CAsyncSocket::OnConnect(nErrorCode);
}

void CMySocket::OnReceive(int nErrorCode)
{
	// TODO: Add your specialized code here and/or call the base class
	if(nErrorCode == 0 && m_pClientDlg != NULL) {
		char buf[1024];
		int nRead = Receive(buf, sizeof(buf) - 1, 0);
		if (nRead > 0) {
			buf[nRead] = '\0';
			CString msg(buf);
			m_pClientDlg->ProcessMessage(msg);
		}
	}
	CAsyncSocket::OnReceive(nErrorCode);
}

void CMySocket::OnClose(int nErrorCode)
{
	if (m_pClientDlg != NULL) {
		if (nErrorCode == 0) {
			m_pClientDlg->PrintMessage(_T(">>> [Server]: Unconnected succesfully"));
		}
		else {
			CString err;
			err.Format(_T(">>> [Server]: Server is forced to unconnected (Error: %d)"), nErrorCode);
			m_pClientDlg->PrintMessage(err);
		}
		Close();
	}
	CAsyncSocket::OnClose(nErrorCode);
}