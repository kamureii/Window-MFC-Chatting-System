
// ServerDlg.h : header file
//

#pragma once
#include "CListenSocket.h"
#include "CClientSocket.h"
#include <vector>

struct CChatChannel {
	CString strChannelName;
	CString strChannelOwner;
	CString strChannelPassword;
	std::vector<CClientSocket*> listMembers;
};

// CServerDlg dialog
class CServerDlg : public CDialogEx
{
// Construction
public:
	CServerDlg(CWnd* pParent = nullptr);	// standard constructor

	CListenSocket m_ListenSocket;
	std::vector<CClientSocket*> m_listClients;
	std::vector<CChatChannel*> m_listChannels;
	void XuLyKhach();
	void PrintMessage(CString str);
	void ProcessMessage(CClientSocket* pSender, CString msg);
	void ClientDisconnected(CClientSocket* pClient);
	void UpdateClientList();
	void UpdateChannelList();
	void RemoveClientFromAllChannels(CClientSocket* pClient);
// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SERVER_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLbnSelchangeList1();
	afx_msg void OnLbnSelchangeListChat();
	CListBox m_listChat;
	CString m_strMessage;
	afx_msg void OnBnClickedBtnSend();
	afx_msg void OnEnChangeEditText();
};
