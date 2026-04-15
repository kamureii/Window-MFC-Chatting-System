#pragma once
#include "afxdialogex.h"


// CJoinChannelDlg dialog

class CJoinChannelDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CJoinChannelDlg)

public:
	CJoinChannelDlg(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CJoinChannelDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_JOIN };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CString m_strJoinPass;
};
