#include "pch.h"
#include "CClientSocket.h"
#include "ServerDlg.h"

CClientSocket::CClientSocket()
{
	m_pServerDlg = nullptr;
}

CClientSocket::~CClientSocket()
{
}

void CClientSocket::OnReceive(int nErrorCode)
{
	// TODO: Add your specialized code here and/or call the base class
	if (nErrorCode == 0 && m_pServerDlg != NULL) {
		char buf[1024];
		int nRead = Receive(buf, sizeof(buf) - 1);
		if (nRead > 0) {
			buf[nRead] = '\0';
			CString message(buf);
			m_pServerDlg->ProcessMessage(this, message);
		}
	}

	CAsyncSocket::OnReceive(nErrorCode);
}

void CClientSocket::OnClose(int nErrorCode)
{
	// TODO: Add your specialized code here and/or call the base class
	if (m_pServerDlg != NULL) {
		// Remove this client from the server's client list
		auto& clients = m_pServerDlg->m_listClients;
		clients.erase(std::remove(clients.begin(), clients.end(), this), clients.end());
		m_pServerDlg->PrintMessage(_T(">>> [System]: A client has disconnected."));
	}
	CAsyncSocket::OnClose(nErrorCode);
}
