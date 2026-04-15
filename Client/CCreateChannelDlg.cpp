// CCreateChannelDlg.cpp : implementation file
//

#include "pch.h"
#include "Client.h"
#include "afxdialogex.h"
#include "CCreateChannelDlg.h"


// CCreateChannelDlg dialog

IMPLEMENT_DYNAMIC(CCreateChannelDlg, CDialogEx)

CCreateChannelDlg::CCreateChannelDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG1, pParent)
	, m_strChanName(_T(""))
	, m_strChanPass(_T(""))
	, m_strChanMembers(_T(""))
{

}

CCreateChannelDlg::~CCreateChannelDlg()
{
}

void CCreateChannelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_NAME, m_strChanName);
	DDX_Text(pDX, IDC_EDIT_PASS, m_strChanPass);
	DDX_Text(pDX, IDC_EDIT_MEMBERS, m_strChanMembers);
}


BEGIN_MESSAGE_MAP(CCreateChannelDlg, CDialogEx)
END_MESSAGE_MAP()


// CCreateChannelDlg message handlers
