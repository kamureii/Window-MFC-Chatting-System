// CJoinChannelDlg.cpp : implementation file
//

#include "pch.h"
#include "Client.h"
#include "afxdialogex.h"
#include "CJoinChannelDlg.h"
#include "resource.h"


// CJoinChannelDlg dialog

IMPLEMENT_DYNAMIC(CJoinChannelDlg, CDialogEx)

CJoinChannelDlg::CJoinChannelDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_JOIN, pParent)
	, m_strJoinPass(_T(""))
{

}

CJoinChannelDlg::~CJoinChannelDlg()
{
}

void CJoinChannelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_JOINPASS, m_strJoinPass);
}


BEGIN_MESSAGE_MAP(CJoinChannelDlg, CDialogEx)
END_MESSAGE_MAP()


// CJoinChannelDlg message handlers
