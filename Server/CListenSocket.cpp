#include "pch.h"
#include "CListenSocket.h"
// include CServerDlg definition for calling XuLyKhach
#include "ServerDlg.h"

CListenSocket::CListenSocket()
{
	m_pServerDlg = nullptr;
}

CListenSocket::~CListenSocket()
{
}

void CListenSocket::OnAccept(int nErrorCode)
{
	// TODO: Add your specialized code here and/or call the base class
	if (nErrorCode == 0 && m_pServerDlg != NULL) {
		m_pServerDlg->XuLyKhach();
	}

	CAsyncSocket::OnAccept(nErrorCode);
}
