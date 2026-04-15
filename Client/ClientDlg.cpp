// ClientDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "Client.h"
#include "ClientDlg.h"
#include "afxdialogex.h"
#include "CMySocket.h"
#include "CLoginDlg.h"
#include "resource.h"
#include "CCreateChannelDlg.h"
#include "CJoinChannelDlg.h"
#include "CChannelInfoDlg.h"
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

// Handlers declared in the header - provide (possibly empty) implementations
// to match the message map and avoid linker errors.
void CClientDlg::OnLbnSelchangeList1()
{
	// No action required for selection change in this sample.
}

void CClientDlg::OnLbnSelchangeCancel()
{
	// Placeholder: originally mapped incorrectly to IDCANCEL; keep as no-op.
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CClientDlg dialog



CClientDlg::CClientDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CLIENT_DIALOG, pParent)
	, m_strMessage(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CClientDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	// Bind the list control to the CListBox member variable
	DDX_Control(pDX, IDC_LIST_CHAT, m_listChat);
	DDX_Text(pDX, IDC_EDIT_TEXT, m_strMessage);
	DDX_Control(pDX, IDC_LIST_USERS, m_listUsers);
	DDX_Control(pDX, IDC_LIST_CHANNELS, m_listChannels);
}

BEGIN_MESSAGE_MAP(CClientDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_CONNECT, &CClientDlg::OnBnClickedBtnConnect)
   // Use the correct list control ID (IDC_LIST_CHAT) instead of undefined IDC_LIST1
	ON_LBN_SELCHANGE(IDC_LIST_CHAT, &CClientDlg::OnLbnSelchangeList1)
	ON_BN_CLICKED(IDC_BTN_SEND, &CClientDlg::OnBnClickedBtnSend)
	ON_EN_CHANGE(IDC_EDIT_TEXT, &CClientDlg::OnEnChangeEditText)
	ON_BN_CLICKED(IDC_BTN_DISCONNECT, &CClientDlg::OnBnClickedBtnDisconnect)
	ON_LBN_SELCHANGE(IDC_LIST_USERS, &CClientDlg::OnLbnSelchangeListUsers)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BTN_CREATE, &CClientDlg::OnBnClickedBtnCreate)
	ON_BN_CLICKED(IDC_BTN_JOIN, &CClientDlg::OnBnClickedBtnJoin)
	ON_LBN_SELCHANGE(IDC_LIST_CHANNELS, &CClientDlg::OnLbnSelchangeListChannels)
	ON_LBN_DBLCLK(IDC_LIST_CHANNELS, &CClientDlg::OnLbnDblclkListChannels)
	ON_BN_CLICKED(IDC_BTN_LEAVE, &CClientDlg::OnBnClickedBtnLeave)
	ON_BN_CLICKED(IDC_BTN_DELETE, &CClientDlg::OnBnClickedBtnDelete)
END_MESSAGE_MAP()


// CClientDlg message handlers

BOOL CClientDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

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

void CClientDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CClientDlg::OnPaint()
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
HCURSOR CClientDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CClientDlg::OnBnClickedBtnConnect()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CLoginDlg loginBox;
	if (loginBox.DoModal() == IDOK) {
		CString strName = loginBox.m_strUsernameInput;

		if (strName.IsEmpty()) {
			MessageBox(_T("Please enter a username to connect!"), _T("Error"), MB_ICONWARNING);
			return;
		}

		m_ClientSocket.m_pClientDlg = this;
		m_ClientSocket.m_strMyName = strName;

		m_ClientSocket.Create(); // Create the socket
		m_ClientSocket.Connect(_T("127.0.0.1"), 9000);

		PrintMessage(_T("Connected to server."));
	}
}
void CClientDlg::PrintMessage(CString str)
{
	CTime t = CTime::GetCurrentTime();

	CString strTime = t.Format(_T("[%H:%M:%S]"));

	CString strWithTime = strTime + str;

	m_listChat.AddString(strWithTime);

	int nCount = m_listChat.GetCount();

	if (nCount > 0) {
		m_listChat.SetTopIndex(nCount - 1);
	}
}
void CClientDlg::OnBnClickedBtnSend()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CString strMsgToSend;

	if (m_strMessage.IsEmpty()) {
		MessageBox(_T("Please enter a message before sending!"));
		return;
	}

	if(m_strChatTarget.IsEmpty()) {
		// Broadcast to all
		strMsgToSend = _T("BROADCAST|") + m_strMessage;
	}
	else if (m_strChatTarget.Left(1) == _T("#")) {
		// Channel message
		CString strChannelName = m_strChatTarget.Mid(1); // strip the '#'
		strMsgToSend = _T("CHANNEL_MSG|") + strChannelName + _T("|") + m_strMessage;
		PrintMessage(_T("To (#") + strChannelName + _T("): ") + m_strMessage);
	}
	else {
		// Private message to a user
		strMsgToSend = _T("PRIVATE|") + m_strChatTarget + _T("|") + m_strMessage;
		PrintMessage(_T("To '") + m_strChatTarget + _T("': ") + m_strMessage);
	}

	CStringA asciiMessage(strMsgToSend);

	m_ClientSocket.Send((LPCSTR)asciiMessage, asciiMessage.GetLength());
	m_strMessage = _T("");
	UpdateData(FALSE);
}

void CClientDlg::OnEnChangeEditText()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}

void CClientDlg::ProcessMessage(CString msg)
{
	CString strCommand, strData;

	AfxExtractSubString(strCommand, msg, 0, '|');
	AfxExtractSubString(strData, msg, 1, '|');

	if(strCommand == _T("LOGIN_FAIL")) {
		MessageBox(_T("Login failed: ") + strData, _T("Error"), MB_ICONERROR);
		
		m_ClientSocket.Close();
		PrintMessage(_T(">>> Please change your username and try again"));
	}
	else if(strCommand == _T("LOGIN_SUCCESS")) {
		PrintMessage(_T(">>> Successfully connected"));

		//GetDlgItem(IDC_EDIT_USERNAME)->EnableWindow(FALSE);
	}
	else if (strCommand == _T("USER_LIST")) {
		m_listUsers.ResetContent();

		int nTotalUsers = 0;
		int temp_i = 0;
		CString strTemp;
		while (AfxExtractSubString(strTemp, strData, temp_i, ',')) {
			if (!strTemp.IsEmpty()) nTotalUsers++;
			temp_i++;
		}

		CString strMyInfo = _T("[Me] ") + m_ClientSocket.m_strMyName;
		m_listUsers.AddString(strMyInfo);

		CString strOnlineHeader;
		strOnlineHeader.Format(_T("-------- Online Users (%d) --------"), nTotalUsers);
		m_listUsers.AddString(strOnlineHeader);

		int i = 0;
		CString strUser;
		while (AfxExtractSubString(strUser, strData, i, ',')) {
			if (!strUser.IsEmpty() && strUser != m_ClientSocket.m_strMyName) m_listUsers.AddString(_T("- ") + strUser);
			i++;
		}
	}
	else if (strCommand == _T("CHAT_ALL")) {
		CString strSender, strMessage;

		AfxExtractSubString(strSender, msg, 1, '|');
		AfxExtractSubString(strMessage, msg, 2, '|');

		PrintMessage(_T("[ALL] ") + strSender + _T(": ") + strMessage);
	}
	else if (strCommand == _T("PRIVATE_MSG")) {
		CString strSender, strMessage;
		AfxExtractSubString(strSender, strData, 0, '|');
		AfxExtractSubString(strMessage, strData, 1, '|');
		PrintMessage(_T("From '") + strSender + _T("': ") + strMessage);
		AfxExtractSubString(strSender, msg, 1, '|');
		AfxExtractSubString(strMessage, msg, 2, '|');
		PrintMessage(_T("From '") + strSender + _T("': ") + strMessage);
	}
	else if(strCommand == _T("MSG")) {
		PrintMessage(strData);
	}
	else if(strCommand == _T("SYS_MSG")) {
		PrintMessage(_T("[System]: ") + strData);
	}
	else if (strCommand == _T("CHANNEL_LIST")) {
		// Handle channel list updates
		UpdateData(TRUE);
		CListBox* pListChannels = (CListBox*)GetDlgItem(IDC_LIST_CHANNELS);

		if (pListChannels != nullptr) {
			pListChannels->ResetContent();
			pListChannels->AddString(_T("--- Available Channels ---"));

			int i = 0;
			CString strChannel;
			while(AfxExtractSubString(strChannel, strData, i, ',')) {
				if (!strChannel.IsEmpty()) pListChannels->AddString(_T("# ") + strChannel);
				i++;
			}
		}
	}
	else if (strCommand == _T("CHANNEL_MSG")) {
		// Received channel message from another user
		// Format: CHANNEL_MSG|senderName|channelName|message
		CString strSender, strChannelName, strMessage;
		AfxExtractSubString(strSender, msg, 1, '|');
		AfxExtractSubString(strChannelName, msg, 2, '|');
		AfxExtractSubString(strMessage, msg, 3, '|');
		PrintMessage(_T("From (") + strSender + _T(") to (#") + strChannelName + _T("): ") + strMessage);
	}
	else if (strCommand == _T("CHANNEL_MSG_ECHO")) {
		// Echo of our own channel message (already displayed locally, so skip)
		// We already display "To (#ChannelName): msg" when sending
	}
	else if (strCommand == _T("CHANNEL_INFO_RESP")) {
		// Format: CHANNEL_INFO_RESP|channelName|ownerName|memberCount|member1,member2,...
		CString strChannelName, strOwner, strMemberCount, strMemberList;
		AfxExtractSubString(strChannelName, msg, 1, '|');
		AfxExtractSubString(strOwner, msg, 2, '|');
		AfxExtractSubString(strMemberCount, msg, 3, '|');
		AfxExtractSubString(strMemberList, msg, 4, '|');

		CChannelInfoDlg dlg;
		dlg.m_strChannelName = strChannelName;
		dlg.m_strOwner = strOwner;
		dlg.m_nMemberCount = _ttoi(strMemberCount);

		// Parse member list
		int i = 0;
		CString strMember;
		while (AfxExtractSubString(strMember, strMemberList, i, ',')) {
			if (!strMember.IsEmpty()) {
				dlg.m_arrMembers.push_back(strMember);
			}
			i++;
		}

		dlg.DoModal();
	}
	else if (strCommand == _T("CHANNEL_QUIT_NOTIFY")) {
		// Format: CHANNEL_QUIT_NOTIFY|channelName|userName
		CString strChannelName, strUserName;
		AfxExtractSubString(strChannelName, msg, 1, '|');
		AfxExtractSubString(strUserName, msg, 2, '|');
		PrintMessage(_T("[System]: ") + strUserName + _T(" has left #") + strChannelName);
	}
	else if (strCommand == _T("DELETE_CHANNEL_CHECK_RESP")) {
		// Format: DELETE_CHANNEL_CHECK_RESP|result
		// result = NOT_OWNER, HAS_PASSWORD, NO_PASSWORD
		if (strData == _T("NOT_OWNER")) {
			MessageBox(_T("Only the owner of the channel have the permission to delete the channel."), _T("Permission Denied"), MB_ICONWARNING);
		}
		else if (strData == _T("HAS_PASSWORD")) {
			// Need to enter password
			CJoinChannelDlg passDlg;
			if (passDlg.DoModal() == IDOK) {
				CString strPassword = passDlg.m_strJoinPass;
				// Now ask confirmation
				CString strConfirm;
				strConfirm.Format(_T("Are you sure you want to delete channel #%s?"), m_strPendingDeleteChannelName);
				if (MessageBox(strConfirm, _T("Confirm Delete"), MB_YESNO | MB_ICONQUESTION) == IDYES) {
					CString strCmd = _T("DELETE_CHANNEL|") + m_strPendingDeleteChannelName + _T("|") + strPassword;
					CStringA asciiCmd(strCmd);
					m_ClientSocket.Send((LPCSTR)asciiCmd, asciiCmd.GetLength());
				}
			}
		}
		else if (strData == _T("NO_PASSWORD")) {
			// Confirm deletion
			CString strConfirm;
			strConfirm.Format(_T("Are you sure you want to delete channel #%s?"), m_strPendingDeleteChannelName);
			if (MessageBox(strConfirm, _T("Confirm Delete"), MB_YESNO | MB_ICONQUESTION) == IDYES) {
				CString strCmd = _T("DELETE_CHANNEL|") + m_strPendingDeleteChannelName + _T("|");
				CStringA asciiCmd(strCmd);
				m_ClientSocket.Send((LPCSTR)asciiCmd, asciiCmd.GetLength());
			}
		}
	}
	else if (strCommand == _T("DELETE_CHANNEL_FAIL")) {
		MessageBox(_T("Delete channel failed: ") + strData, _T("Error"), MB_ICONERROR);
	}
	else if (strCommand == _T("DELETE_CHANNEL_CONFIRM")) {
		// Owner confirmation that channel was deleted
		CString strChannelName;
		AfxExtractSubString(strChannelName, msg, 1, '|');
		PrintMessage(_T("[System]: Channel #") + strChannelName + _T(" has been deleted successfully."));

		// If we were chatting to this channel, reset
		if (m_strChatTarget == _T("#") + strChannelName) {
			m_strChatTarget = _T("");
			GetDlgItem(IDC_STATIC_CHAT_MODE)->SetWindowText(_T("All:"));
		}
		if (m_strLastPrivateTarget == _T("#") + strChannelName) {
			m_strLastPrivateTarget = _T("");
		}
	}
	else if (strCommand == _T("CHANNEL_DELETED")) {
		// A channel we were a member of was deleted by the owner
		// Format: CHANNEL_DELETED|channelName
		CString strChannelName;
		AfxExtractSubString(strChannelName, msg, 1, '|');
		PrintMessage(_T("#") + strChannelName + _T(": The owner has disbanded the channel."));

		// If we were chatting to this channel, reset
		if (m_strChatTarget == _T("#") + strChannelName) {
			m_strChatTarget = _T("");
			GetDlgItem(IDC_STATIC_CHAT_MODE)->SetWindowText(_T("All:"));
		}
		if (m_strLastPrivateTarget == _T("#") + strChannelName) {
			m_strLastPrivateTarget = _T("");
		}
	}
	else {
		// Handle unknown commands or log them
		PrintMessage(_T("Unknown command received: ") + msg);
	}
}
void CClientDlg::OnBnClickedBtnDisconnect()
{
	// TODO: Add your control notification handler code here
	if (m_ClientSocket.m_hSocket != INVALID_SOCKET) {
		CString strQuit = _T("QUIT|") + m_ClientSocket.m_strMyName;
		CStringA asciiQuit(strQuit);
		m_ClientSocket.Send((LPCSTR)asciiQuit, asciiQuit.GetLength());
	}

	m_ClientSocket.Close();

	m_listUsers.ResetContent();
	m_listChannels.ResetContent();
	m_strChatTarget = _T("");
	m_strLastPrivateTarget = _T("");
	GetDlgItem(IDC_STATIC_CHAT_MODE)->SetWindowText(_T("All:"));

	PrintMessage(_T(">>> Disconnected from server."));

	GetDlgItem(IDC_EDIT_USERNAME)->EnableWindow(TRUE);
	GetDlgItem(IDC_BTN_CONNECT)->EnableWindow(TRUE);
	GetDlgItem(IDC_BTN_DISCONNECT)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_SEND)->EnableWindow(FALSE);

}

void CClientDlg::OnLbnSelchangeListUsers()
{
	// TODO: Add your control notification handler code here
	int nIndex = m_listUsers.GetCurSel();

	if (nIndex != LB_ERR) {
		if (nIndex <= 1) {
			m_listUsers.SetCurSel(-1); // Deselect the first item (the user's own name)
			return;
		}

		CString strSelectedUser;
		m_listUsers.GetText(nIndex, strSelectedUser);
		strSelectedUser = strSelectedUser.Mid(2); 
		
		if (strSelectedUser == m_ClientSocket.m_strMyName) {
			return;
		}

		m_strChatTarget = strSelectedUser;

		CString strMode = _T("To '") + m_strChatTarget + _T("': ");
		GetDlgItem(IDC_STATIC_CHAT_MODE)->SetWindowText(strMode);

		m_strChatTarget = strSelectedUser;
		m_strLastPrivateTarget = strSelectedUser;

		// Deselect channel list when user is selected
		m_listChannels.SetCurSel(-1);
	}
	
}

BOOL CClientDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_RETURN) {
			OnBnClickedBtnSend();
			return TRUE; // Consume the message
		}

		if (pMsg->wParam == VK_TAB) {
			// Toggle between the most recent target (user or channel) and All
			if (!m_strLastPrivateTarget.IsEmpty()) {
				if (m_strChatTarget.IsEmpty()) {
					// Switch to last target
					m_strChatTarget = m_strLastPrivateTarget;
					if (m_strChatTarget.Left(1) == _T("#")) {
						// Channel target
						GetDlgItem(IDC_STATIC_CHAT_MODE)->SetWindowText(m_strChatTarget + _T(":"));
					}
					else {
						// User target
						GetDlgItem(IDC_STATIC_CHAT_MODE)->SetWindowText(_T("To '") + m_strChatTarget + _T("': "));
					}
				}
				else {
					// Switch to All
					m_strChatTarget = _T("");
					GetDlgItem(IDC_STATIC_CHAT_MODE)->SetWindowText(_T("All:"));
				}
			}
			return TRUE;
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
void CClientDlg::OnClose()
{
	// TODO: Add your message handler code here and/or call default
	if (m_ClientSocket.m_hSocket != INVALID_SOCKET) {
		CString strQuit = _T("QUIT|") + m_ClientSocket.m_strMyName;
		CStringA asciiQuit(strQuit);
		m_ClientSocket.Send((LPCSTR)asciiQuit, asciiQuit.GetLength());
		m_ClientSocket.Close();
	}
	CDialogEx::OnClose();
}
void CClientDlg::OnBnClickedBtnCreate()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CCreateChannelDlg dlg;

	if (dlg.DoModal() == IDOK) {
		CString strChanName = dlg.m_strChanName;
		CString strChanPass = dlg.m_strChanPass;
		CString strChanMembers = dlg.m_strChanMembers;
		if (strChanName.IsEmpty()) {
			MessageBox(_T("Please enter a channel name!"), _T("Error"), MB_ICONWARNING);
			return;
		}
		CString strCreateCmd = _T("CREATE_CHANNEL|") + strChanName + _T("|") + strChanPass + _T("|") + strChanMembers;
		CStringA asciiCmd(strCreateCmd);
		m_ClientSocket.Send((LPCSTR)asciiCmd, asciiCmd.GetLength());
	}

}

void CClientDlg::OnBnClickedBtnJoin()
{
	// TODO: Add your control notification handler code here
	CListBox* pListChannels = (CListBox*)GetDlgItem(IDC_LIST_CHANNELS);

	if (pListChannels == nullptr) {
		MessageBox(_T("Channel list not found!"), _T("Error"), MB_ICONERROR);
		return;
	}

	int nIndex = pListChannels->GetCurSel();
	if (nIndex == LB_ERR) {
		MessageBox(_T("Please select a channel to join!"), _T("Error"), MB_ICONWARNING);
		return;
	}

	CString strSelectedChannel;
	m_listChannels.GetText(nIndex, strSelectedChannel);

	strSelectedChannel.Replace(_T("[*] "), _T(""));
	strSelectedChannel.Replace(_T("# "), _T(""));  
	strSelectedChannel.Trim();

	CJoinChannelDlg dlg;

	if (dlg.DoModal() == IDOK) {
		CString strJoinPass = dlg.m_strJoinPass;
		CString strJoinCmd = _T("JOIN_CHANNEL|") + strSelectedChannel + _T("|") + strJoinPass;
		CStringA asciiCmd(strJoinCmd);

		m_ClientSocket.Send((LPCSTR)asciiCmd, asciiCmd.GetLength());
	}
}

// ==================== Channel Feature Handlers ====================

void CClientDlg::OnLbnSelchangeListChannels()
{
	int nIndex = m_listChannels.GetCurSel();

	if (nIndex == LB_ERR || nIndex == 0) {
		// Header line or nothing selected
		m_listChannels.SetCurSel(-1);
		return;
	}

	CString strSelectedChannel;
	m_listChannels.GetText(nIndex, strSelectedChannel);

	// Check if user is a member (has [*] prefix)
	bool bJoined = (strSelectedChannel.Find(_T("[*]")) != -1);

	// Strip prefixes to get channel name
	strSelectedChannel.Replace(_T("[*] "), _T(""));
	strSelectedChannel.Replace(_T("# "), _T(""));
	strSelectedChannel.Trim();

	if (!bJoined) {
		// Not a member, can't chat in this channel
		return;
	}

	// Set chat target to this channel
	m_strChatTarget = _T("#") + strSelectedChannel;
	m_strLastPrivateTarget = m_strChatTarget; // Track as last target for Tab toggle

	CString strMode = m_strChatTarget + _T(":");
	GetDlgItem(IDC_STATIC_CHAT_MODE)->SetWindowText(strMode);

	// Deselect user list when channel is selected
	m_listUsers.SetCurSel(-1);
}

void CClientDlg::OnLbnDblclkListChannels()
{
	int nIndex = m_listChannels.GetCurSel();

	if (nIndex == LB_ERR || nIndex == 0) {
		return;
	}

	CString strSelectedChannel;
	m_listChannels.GetText(nIndex, strSelectedChannel);

	// Strip prefixes
	strSelectedChannel.Replace(_T("[*] "), _T(""));
	strSelectedChannel.Replace(_T("# "), _T(""));
	strSelectedChannel.Trim();

	if (strSelectedChannel.IsEmpty()) return;

	// Request channel info from server
	CString strCmd = _T("CHANNEL_INFO|") + strSelectedChannel;
	CStringA asciiCmd(strCmd);
	m_ClientSocket.Send((LPCSTR)asciiCmd, asciiCmd.GetLength());
}

void CClientDlg::OnBnClickedBtnLeave()
{
	int nIndex = m_listChannels.GetCurSel();

	if (nIndex == LB_ERR || nIndex == 0) {
		MessageBox(_T("Please select a channel to leave!"), _T("Error"), MB_ICONWARNING);
		return;
	}

	CString strSelectedChannel;
	m_listChannels.GetText(nIndex, strSelectedChannel);

	// Check if user is a member
	if (strSelectedChannel.Find(_T("[*]")) == -1) {
		MessageBox(_T("You are not a member of this channel!"), _T("Error"), MB_ICONWARNING);
		return;
	}

	// Strip prefixes
	strSelectedChannel.Replace(_T("[*] "), _T(""));
	strSelectedChannel.Replace(_T("# "), _T(""));
	strSelectedChannel.Trim();

	CString strConfirm;
	strConfirm.Format(_T("Are you sure you want to quit #%s?"), strSelectedChannel);
	if (MessageBox(strConfirm, _T("Confirm Quit"), MB_YESNO | MB_ICONQUESTION) == IDYES) {
		CString strCmd = _T("QUIT_CHANNEL|") + strSelectedChannel;
		CStringA asciiCmd(strCmd);
		m_ClientSocket.Send((LPCSTR)asciiCmd, asciiCmd.GetLength());

		// If we were chatting to this channel, reset
		if (m_strChatTarget == _T("#") + strSelectedChannel) {
			m_strChatTarget = _T("");
			GetDlgItem(IDC_STATIC_CHAT_MODE)->SetWindowText(_T("All:"));
		}
		if (m_strLastPrivateTarget == _T("#") + strSelectedChannel) {
			m_strLastPrivateTarget = _T("");
		}
	}
}

void CClientDlg::OnBnClickedBtnDelete()
{
	int nIndex = m_listChannels.GetCurSel();

	if (nIndex == LB_ERR || nIndex == 0) {
		MessageBox(_T("Please select a channel to delete!"), _T("Error"), MB_ICONWARNING);
		return;
	}

	CString strSelectedChannel;
	m_listChannels.GetText(nIndex, strSelectedChannel);

	// Strip prefixes
	strSelectedChannel.Replace(_T("[*] "), _T(""));
	strSelectedChannel.Replace(_T("# "), _T(""));
	strSelectedChannel.Trim();

	// Store the channel name for use in the response handler
	m_strPendingDeleteChannelName = strSelectedChannel;

	// Ask server to check ownership and password status
	CString strCmd = _T("DELETE_CHANNEL_CHECK|") + strSelectedChannel;
	CStringA asciiCmd(strCmd);
	m_ClientSocket.Send((LPCSTR)asciiCmd, asciiCmd.GetLength());
}
