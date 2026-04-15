#pragma once
#include "afxdialogex.h"
#include <vector>

// CChannelInfoDlg dialog - shows channel details (owner, member count, member list)

class CChannelInfoDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CChannelInfoDlg)

public:
	CChannelInfoDlg(CWnd* pParent = nullptr);
	virtual ~CChannelInfoDlg();

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_CHANNEL_INFO };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

public:
	CString m_strChannelName;
	CString m_strOwner;
	int m_nMemberCount;
	std::vector<CString> m_arrMembers;
};
