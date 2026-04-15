#pragma once
#include "afxdialogex.h"


// CCreateChannelDlg dialog

class CCreateChannelDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CCreateChannelDlg)

public:
	CCreateChannelDlg(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CCreateChannelDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG1 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CString m_strChanName;
	CString m_strChanPass;
	CString m_strChanMembers;
};
