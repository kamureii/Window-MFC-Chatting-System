// CChannelInfoDlg.cpp : implementation file
//

#include "pch.h"
#include "Client.h"
#include "afxdialogex.h"
#include "CChannelInfoDlg.h"
#include "resource.h"

// CChannelInfoDlg dialog

IMPLEMENT_DYNAMIC(CChannelInfoDlg, CDialogEx)

CChannelInfoDlg::CChannelInfoDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_CHANNEL_INFO, pParent)
	, m_strChannelName(_T(""))
	, m_strOwner(_T(""))
	, m_nMemberCount(0)
{
}

CChannelInfoDlg::~CChannelInfoDlg()
{
}

void CChannelInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BOOL CChannelInfoDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Set dialog title
	CString strTitle = _T("Channel Info: #") + m_strChannelName;
	SetWindowText(strTitle);

	// Set member count
	CString strCount;
	strCount.Format(_T("Members: %d"), m_nMemberCount);
	GetDlgItem(IDC_STATIC_CHAN_MEMBER_COUNT)->SetWindowText(strCount);

	// Set owner
	CString strOwner = _T("Owner: ") + m_strOwner;
	GetDlgItem(IDC_STATIC_CHAN_OWNER)->SetWindowText(strOwner);

	// Fill member list
	CListBox* pList = (CListBox*)GetDlgItem(IDC_LIST_CHAN_MEMBERS);
	if (pList != nullptr) {
		for (const auto& member : m_arrMembers) {
			pList->AddString(member);
		}
	}

	return TRUE;
}

BEGIN_MESSAGE_MAP(CChannelInfoDlg, CDialogEx)
END_MESSAGE_MAP()
