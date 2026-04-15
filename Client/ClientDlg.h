// ClientDlg.h : header file
//

#pragma once
#include "CMySocket.h"
#include "CChannelInfoDlg.h"

// CClientDlg dialog
class CClientDlg : public CDialogEx
{
// Construction
public:
	CClientDlg(CWnd* pParent = nullptr);	// standard constructor

	CMySocket m_ClientSocket;
	CString m_strLastPrivateTarget;  // Last target (user or #channel)
	CString m_strChatTarget;
	void ProcessMessage(CString msg);
	void PrintMessage(CString msg);
// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CLIENT_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnConnect();
	afx_msg void OnLbnSelchangeList1();
	afx_msg void OnLbnSelchangeCancel();
	afx_msg void OnBnClickedBtnSend();
    CListBox m_listChat;
	CString m_strMessage;
	afx_msg void OnEnChangeEditText();
	afx_msg void OnBnClickedBtnDisconnect();
	CListBox m_listUsers;
	afx_msg void OnLbnSelchangeListUsers();
	afx_msg void OnClose();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedBtnCreate();
	afx_msg void OnBnClickedBtnJoin();
	CListBox m_listChannels;

	// Channel features
	afx_msg void OnLbnSelchangeListChannels();
	afx_msg void OnLbnDblclkListChannels();
	afx_msg void OnBnClickedBtnLeave();
	afx_msg void OnBnClickedBtnDelete();

	// Pending delete state
	CString m_strPendingDeleteChannelName;
};

