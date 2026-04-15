
// ServerDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "Server.h"
#include "ServerDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CServerDlg::OnLbnSelchangeListChat()
{
	// Selection changed in chat list - no action needed currently
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CServerDlg dialog



CServerDlg::CServerDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SERVER_DIALOG, pParent)
	, m_strMessage(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CServerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_CHAT, m_listChat);
	DDX_Text(pDX, IDC_EDIT_TEXT, m_strMessage);
}

BEGIN_MESSAGE_MAP(CServerDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_LBN_SELCHANGE(IDC_LIST_CHAT, &CServerDlg::OnLbnSelchangeListChat)
	ON_BN_CLICKED(IDC_BTN_SEND, &CServerDlg::OnBnClickedBtnSend)
	ON_EN_CHANGE(IDC_EDIT_TEXT, &CServerDlg::OnEnChangeEditText)
END_MESSAGE_MAP()


// CServerDlg message handlers

BOOL CServerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.
	m_ListenSocket.m_pServerDlg = this;
	m_ListenSocket.Create(9000);
	m_ListenSocket.Listen();

	//m_ClientSocket.m_pServerDlg = this;

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CServerDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CServerDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CServerDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CServerDlg::XuLyKhach()
{
	CClientSocket* pNewClient = new CClientSocket();
	pNewClient->m_pServerDlg = this;

	if (m_ListenSocket.Accept(*pNewClient)) {
		m_listClients.push_back(pNewClient);
		PrintMessage(_T(">>> [System]: A new client has connected successfully!"));
	}
	else {
		delete pNewClient;
	}
}

void CServerDlg::PrintMessage(CString str)
{
	m_listChat.AddString(str);

	int viTriDongCuoi = m_listChat.GetCount() - 1;

	m_listChat.SetCurSel(viTriDongCuoi);
}

void CServerDlg::OnBnClickedBtnSend()
{
	UpdateData(TRUE);
	if (m_strMessage.IsEmpty()) {
		MessageBox(_T("Please enter a message before sending!"));
		return;
	}

	CString strSend = _T("MSG|Server: ") + m_strMessage;
	CStringA asciiMessage(strSend);

	for (int i = 0; i < (int)m_listClients.size(); i++) {
		m_listClients[i]->Send((LPCSTR)asciiMessage, asciiMessage.GetLength());
	}

	PrintMessage(_T("Server: ") + m_strMessage);

	m_strMessage = _T("");
	UpdateData(FALSE);
}

void CServerDlg::OnEnChangeEditText()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}

void CServerDlg::ProcessMessage(CClientSocket* pSender, CString msg)
{
	CString strCommand, strData;

	AfxExtractSubString(strCommand, msg, 0, '|');
	AfxExtractSubString(strData, msg, 1, '|');

	if (strCommand == _T("LOGIN")) {
		CString strUserName = strData;
		bool isExistingUser = false;

		for (int i = 0; i < (int)m_listClients.size(); i++) {
			if (m_listClients[i]->m_strUserName.CompareNoCase(strUserName) == 0) {
				isExistingUser = true;
				break;
			}
		}

		if (isExistingUser) {
			CString strMessage = _T("LOGIN_FAIL|Username already exists. Please choose another one.");
			CStringA asciiMessage(strMessage);
			pSender->Send((LPCSTR)asciiMessage, asciiMessage.GetLength());
		}
		else {
			pSender->m_strUserName = strUserName;
			CString strMessage = _T("LOGIN_SUCCESS|");
			CStringA asciiMessage(strMessage);
			pSender->Send((LPCSTR)asciiMessage, asciiMessage.GetLength());
			PrintMessage(_T(">>> [System]: ") + strUserName + _T(" has logged in."));
		}
		UpdateClientList();
	}
	else if (strCommand == _T("MSG")) {
		PrintMessage(pSender->m_strUserName + _T(": ") + strData);

		// Broadcast to all other connected clients
		CString strBroadcast = _T("MSG|") + pSender->m_strUserName + _T(": ") + strData;
		CStringA asciiBroadcast(strBroadcast);
		for (int i = 0; i < (int)m_listClients.size(); i++) {
			if (m_listClients[i] != pSender) {
				m_listClients[i]->Send((LPCSTR)asciiBroadcast, asciiBroadcast.GetLength());
			}
		}
	}
	else if (strCommand == _T("BROADCAST")) {
		CString strBroadcast = _T("CHAT_ALL|") + pSender->m_strUserName + _T("|") + strData;
		CStringA asciiBroadcast(strBroadcast);
		for (int i = 0; i < (int)m_listClients.size(); i++) {
			m_listClients[i]->Send((LPCSTR)asciiBroadcast, asciiBroadcast.GetLength());
		}

		PrintMessage(_T("[ALL] ") + pSender->m_strUserName + _T(": ") + strData);
	}
	else if (strCommand == _T("PRIVATE")) {
		CString strRecipient, strMessage;
		AfxExtractSubString(strRecipient, msg, 1, '|');
		AfxExtractSubString(strMessage, msg, 2, '|');
		CString strPrivateMsg = _T("PRIVATE_MSG|") + pSender->m_strUserName + _T("|") + strMessage;
		CStringA asciiPrivateMsg(strPrivateMsg);
		for (int i = 0; i < (int)m_listClients.size(); i++) {
			if (m_listClients[i]->m_strUserName.CompareNoCase(strRecipient) == 0) {
				m_listClients[i]->Send((LPCSTR)asciiPrivateMsg, asciiPrivateMsg.GetLength());
				break;
			}
		}
	}
	else if (strCommand == _T("QUIT")) {
		CString strLeaver = pSender->m_strUserName;

		// Remove from all channels before removing from client list
		RemoveClientFromAllChannels(pSender);

		for (auto it = m_listClients.begin(); it != m_listClients.end(); ++it) {
			if (*it == pSender) {
				(*it)->Close();
				delete* it;
				m_listClients.erase(it);
				break;
			}
		}
		CString strNotify = _T("CHAT_ALL|[System]|") + strLeaver + _T(" has left the chat");
		CStringA asciiNotify(strNotify);

		for (int i = 0; i < (int)m_listClients.size(); ++i) {
			m_listClients[i]->Send((LPCSTR)asciiNotify, asciiNotify.GetLength());
		}

		UpdateClientList();
		UpdateChannelList();
	}
	else if (strCommand == _T("CREATE_CHANNEL")) {
		CString strChannelName, strPassword, strMembers;
		AfxExtractSubString(strChannelName, msg, 1, '|');
		AfxExtractSubString(strPassword, msg, 2, '|');
		AfxExtractSubString(strMembers, msg, 3, '|');

		CChatChannel* pNewChannel = new CChatChannel();
		pNewChannel->strChannelName = strChannelName;
		pNewChannel->strChannelOwner = pSender->m_strUserName;
		pNewChannel->strChannelPassword = strPassword;
		pNewChannel->listMembers.push_back(pSender);

		if (!strMembers.IsEmpty()) {
			int pos = 0;
			CString strToken;
			while (!(strToken = strMembers.Tokenize(_T(","), pos)).IsEmpty()) {

				strToken.Trim();

				for (auto pClient : m_listClients) {

					pClient->m_strUserName.Trim();
					if (pClient->m_strUserName.CompareNoCase(strToken) == 0) {
						pNewChannel->listMembers.push_back(pClient);

						CString inviteMsg = _T("SYS_MSG|You are invited into channel: ") + strChannelName;
						CStringA asciiMsg(inviteMsg);
						pClient->Send((LPCSTR)asciiMsg, asciiMsg.GetLength());

						Sleep(50);
						break;
					}
				}
			}
		}

		m_listChannels.push_back(pNewChannel);

		CString strSuccess = _T("SYS_MSG|Channel created successfully!");
		CStringA asciiSuccess(strSuccess);
		pSender->Send((LPCSTR)asciiSuccess, asciiSuccess.GetLength());

		Sleep(100);

		UpdateChannelList();
	}
	else if (strCommand == _T("JOIN_CHANNEL")) {
		CString strChannelName, strPassword;
		AfxExtractSubString(strChannelName, msg, 1, '|');
		AfxExtractSubString(strPassword, msg, 2, '|');
		for (auto pChannel : m_listChannels) {
			if (pChannel->strChannelName.CompareNoCase(strChannelName) == 0) {
				if (pChannel->strChannelPassword.IsEmpty() || pChannel->strChannelPassword.CompareNoCase(strPassword) == 0) {
					bool alreadyMember = false;
					for (auto pMember : pChannel->listMembers) {
						if (pMember == pSender) {
							alreadyMember = true;
							break;
						}
					}
					if (!alreadyMember) {
						pChannel->listMembers.push_back(pSender);
						CString joinMsg = _T("SYS_MSG|You have joined channel: ") + strChannelName;
						CStringA asciiMsg(joinMsg);
						pSender->Send((LPCSTR)asciiMsg, asciiMsg.GetLength());
						Sleep(50);

						UpdateChannelList();
						Sleep(50);
					}

					CString msgNotify = _T("SYS_MSG|") + pSender->m_strUserName + _T(" just join channel!");
					CStringA asciiMsgNotify(msgNotify);
					for (auto pMember : pChannel->listMembers) {
						if (pMember != pSender) {
							pMember->Send((LPCSTR)asciiMsgNotify, asciiMsgNotify.GetLength());
						}
					}
				}
				else {
					CString failMsg = _T("SYS_MSG|Incorrect password for channel: ") + strChannelName;
					CStringA asciiMsg(failMsg);
					pSender->Send((LPCSTR)asciiMsg, asciiMsg.GetLength());
				}
				break;
			}
		}
	}
	else if (strCommand == _T("CHANNEL_MSG")) {
		// Format: CHANNEL_MSG|channelName|message
		CString strChannelName, strMessage;
		AfxExtractSubString(strChannelName, msg, 1, '|');
		AfxExtractSubString(strMessage, msg, 2, '|');

		for (auto pChannel : m_listChannels) {
			if (pChannel->strChannelName.CompareNoCase(strChannelName) == 0) {
				// Verify sender is a member
				bool isMember = false;
				for (auto pMember : pChannel->listMembers) {
					if (pMember == pSender) {
						isMember = true;
						break;
					}
				}

				if (isMember) {
					// Forward to all members except sender
					CString strForward = _T("CHANNEL_MSG|") + pSender->m_strUserName + _T("|") + strChannelName + _T("|") + strMessage;
					CStringA asciiForward(strForward);
					for (auto pMember : pChannel->listMembers) {
						if (pMember != pSender) {
							pMember->Send((LPCSTR)asciiForward, asciiForward.GetLength());
						}
					}

					// Log on server
					PrintMessage(_T("[#") + strChannelName + _T("] ") + pSender->m_strUserName + _T(": ") + strMessage);
				}
				break;
			}
		}
	}
	else if (strCommand == _T("CHANNEL_INFO")) {
		// Format: CHANNEL_INFO|channelName
		CString strChannelName;
		AfxExtractSubString(strChannelName, msg, 1, '|');

		for (auto pChannel : m_listChannels) {
			if (pChannel->strChannelName.CompareNoCase(strChannelName) == 0) {
				// Build member list
				CString strMembers;
				for (int i = 0; i < (int)pChannel->listMembers.size(); i++) {
					strMembers += pChannel->listMembers[i]->m_strUserName;
					if (i < (int)pChannel->listMembers.size() - 1) {
						strMembers += _T(",");
					}
				}

				CString strMemberCount;
				strMemberCount.Format(_T("%d"), (int)pChannel->listMembers.size());

				// Send response: CHANNEL_INFO_RESP|channelName|owner|memberCount|member1,member2,...
				CString strResp = _T("CHANNEL_INFO_RESP|") + strChannelName + _T("|") + pChannel->strChannelOwner + _T("|") + strMemberCount + _T("|") + strMembers;
				CStringA asciiResp(strResp);
				pSender->Send((LPCSTR)asciiResp, asciiResp.GetLength());
				break;
			}
		}
	}
	else if (strCommand == _T("QUIT_CHANNEL")) {
		// Format: QUIT_CHANNEL|channelName
		CString strChannelName;
		AfxExtractSubString(strChannelName, msg, 1, '|');

		for (auto pChannel : m_listChannels) {
			if (pChannel->strChannelName.CompareNoCase(strChannelName) == 0) {
				// Remove sender from members
				auto& members = pChannel->listMembers;
				members.erase(std::remove(members.begin(), members.end(), pSender), members.end());

				// Notify remaining members
				CString strNotifyMsg = _T("CHANNEL_QUIT_NOTIFY|") + strChannelName + _T("|") + pSender->m_strUserName;
				CStringA asciiNotify(strNotifyMsg);
				for (auto pMember : pChannel->listMembers) {
					pMember->Send((LPCSTR)asciiNotify, asciiNotify.GetLength());
				}

				// Send confirmation to sender
				CString strConfirm = _T("SYS_MSG|You have left channel: ") + strChannelName;
				CStringA asciiConfirm(strConfirm);
				pSender->Send((LPCSTR)asciiConfirm, asciiConfirm.GetLength());

				Sleep(50);

				PrintMessage(_T(">>> [System]: ") + pSender->m_strUserName + _T(" left channel #") + strChannelName);

				UpdateChannelList();
				break;
			}
		}
	}
	else if (strCommand == _T("DELETE_CHANNEL_CHECK")) {
		// Format: DELETE_CHANNEL_CHECK|channelName
		CString strChannelName;
		AfxExtractSubString(strChannelName, msg, 1, '|');

		for (auto pChannel : m_listChannels) {
			if (pChannel->strChannelName.CompareNoCase(strChannelName) == 0) {
				if (pChannel->strChannelOwner.CompareNoCase(pSender->m_strUserName) != 0) {
					// Not the owner
					CString strResp = _T("DELETE_CHANNEL_CHECK_RESP|NOT_OWNER");
					CStringA asciiResp(strResp);
					pSender->Send((LPCSTR)asciiResp, asciiResp.GetLength());
				}
				else if (!pChannel->strChannelPassword.IsEmpty()) {
					// Owner, has password
					CString strResp = _T("DELETE_CHANNEL_CHECK_RESP|HAS_PASSWORD");
					CStringA asciiResp(strResp);
					pSender->Send((LPCSTR)asciiResp, asciiResp.GetLength());
				}
				else {
					// Owner, no password
					CString strResp = _T("DELETE_CHANNEL_CHECK_RESP|NO_PASSWORD");
					CStringA asciiResp(strResp);
					pSender->Send((LPCSTR)asciiResp, asciiResp.GetLength());
				}
				break;
			}
		}
	}
	else if (strCommand == _T("DELETE_CHANNEL")) {
		// Format: DELETE_CHANNEL|channelName|password
		CString strChannelName, strPassword;
		AfxExtractSubString(strChannelName, msg, 1, '|');
		AfxExtractSubString(strPassword, msg, 2, '|');

		for (auto it = m_listChannels.begin(); it != m_listChannels.end(); ++it) {
			CChatChannel* pChannel = *it;
			if (pChannel->strChannelName.CompareNoCase(strChannelName) == 0) {
				// Verify owner
				if (pChannel->strChannelOwner.CompareNoCase(pSender->m_strUserName) != 0) {
					CString strFail = _T("DELETE_CHANNEL_FAIL|Only the owner can delete the channel.");
					CStringA asciiFail(strFail);
					pSender->Send((LPCSTR)asciiFail, asciiFail.GetLength());
					break;
				}

				// Check password if channel has one
				if (!pChannel->strChannelPassword.IsEmpty() && pChannel->strChannelPassword.CompareNoCase(strPassword) != 0) {
					CString strFail = _T("DELETE_CHANNEL_FAIL|Incorrect password.");
					CStringA asciiFail(strFail);
					pSender->Send((LPCSTR)asciiFail, asciiFail.GetLength());
					break;
				}

				// Notify all members (except owner) that channel is disbanded
				CString strDelNotify = _T("CHANNEL_DELETED|") + strChannelName;
				CStringA asciiDelNotify(strDelNotify);
				for (auto pMember : pChannel->listMembers) {
					if (pMember != pSender) {
						pMember->Send((LPCSTR)asciiDelNotify, asciiDelNotify.GetLength());
					}
				}

				// Confirm to owner
				CString strConfirm = _T("DELETE_CHANNEL_CONFIRM|") + strChannelName;
				CStringA asciiConfirm(strConfirm);
				pSender->Send((LPCSTR)asciiConfirm, asciiConfirm.GetLength());

				Sleep(50);

				PrintMessage(_T(">>> [System]: Channel #") + strChannelName + _T(" has been deleted by ") + pSender->m_strUserName);

				// Remove and delete channel
				delete pChannel;
				m_listChannels.erase(it);

				Sleep(50);
				UpdateChannelList();
				break;
			}
		}
	}
}

void CServerDlg::ClientDisconnected(CClientSocket* pClient)
{
	CString strUserName = pClient->m_strUserName;

	// Remove from all channels first (same as quitting all channels)
	RemoveClientFromAllChannels(pClient);

	auto it = std::find(m_listClients.begin(), m_listClients.end(), pClient);
	if (it != m_listClients.end()) {
		m_listClients.erase(it);
		PrintMessage(_T(">>> [System]: ") + pClient->m_strUserName + _T(" has disconnected."));

		CString msgNotify = _T("CHAT_ALL|System|") + strUserName + _T(" has disconnected");
		CStringA asciiMsg(msgNotify);

		for (int i = 0; i < (int)m_listClients.size(); i++) {
			m_listClients[i]->Send((LPCSTR)asciiMsg, asciiMsg.GetLength());
		}
	}

	pClient->Close();
	delete pClient;

	UpdateClientList();
	UpdateChannelList();
}

void CServerDlg::UpdateClientList()
{
	// Prevent TCP socket buffer merge from preceding sends
	Sleep(50);

	// This function can be used to update any UI elements that show the list of connected clients
	// For example, you could have a list box that shows all connected usernames and refresh it here

	CString strData = _T("");

	for (int i = 0; i < (int)m_listClients.size(); i++) {
		strData += m_listClients[i]->m_strUserName;
		if (i < (int)m_listClients.size() - 1) {
			strData += _T(",");
		}
	}

	CString strMessage = _T("USER_LIST|") + strData;	
	CStringA asciiMessage(strMessage);

	for (int i = 0; i < (int)m_listClients.size(); i++) {
		m_listClients[i]->Send((LPCSTR)asciiMessage, asciiMessage.GetLength());
	}
}

void CServerDlg::UpdateChannelList()
{
	for (auto pClient : m_listClients) {
		CString strNotify = _T("CHANNEL_LIST|");

		for (auto pChannel : m_listChannels) {
			bool bJoined = false;
			for (auto pMember : pChannel->listMembers) {
				if (pMember == pClient) {
					bJoined = true;
					break;
				}
			}

			if (bJoined) {
				strNotify += _T("[*] ") + pChannel->strChannelName + _T(",");
			}
			else {
				strNotify += pChannel->strChannelName + _T(",");
			}
		}

		CStringA asciiNotify(strNotify);
		pClient->Send((LPCSTR)asciiNotify, asciiNotify.GetLength());
	}
}

void CServerDlg::RemoveClientFromAllChannels(CClientSocket* pClient)
{
	CString strUserName = pClient->m_strUserName;

	for (auto pChannel : m_listChannels) {
		auto& members = pChannel->listMembers;
		bool wasMember = false;

		for (auto it = members.begin(); it != members.end(); ++it) {
			if (*it == pClient) {
				members.erase(it);
				wasMember = true;
				break;
			}
		}

		if (wasMember) {
			// Notify remaining members
			CString strNotifyMsg = _T("CHANNEL_QUIT_NOTIFY|") + pChannel->strChannelName + _T("|") + strUserName;
			CStringA asciiNotify(strNotifyMsg);
			for (auto pMember : members) {
				pMember->Send((LPCSTR)asciiNotify, asciiNotify.GetLength());
			}
		}
	}
}