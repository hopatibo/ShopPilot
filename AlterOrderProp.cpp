// AlterOrderProp.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "AlterOrderProp.h"
#include ".\alterorderprop.h"
#include "FileDialogs.h"
#include "istooldoc.h"
#include "util.h"


// CAlterOrderProp-Dialogfeld

IMPLEMENT_DYNCREATE(CAlterOrderProp, CDialog)

BEGIN_MESSAGE_MAP(CAlterOrderProp, CDialog)

	ON_BN_CLICKED(IDC_EDIT_1, OnBnClickedEdit1)
	ON_BN_CLICKED(IDC_VORL_AUSW_1, OnVorlAusw1)
	ON_BN_CLICKED(IDC_EDIT_2, OnBnClickedEdit2)
	ON_BN_CLICKED(IDC_VORL_AUSW_2, OnVorlAusw2)
	ON_BN_CLICKED(IDC_EDIT_3, OnBnClickedEdit3)
	ON_BN_CLICKED(IDC_VORL_AUSW_3, OnVorlAusw3)
	ON_BN_CLICKED(IDC_EDIT4, OnBnClickedEdit4)
	ON_BN_CLICKED(IDC_VORL_AUSW_4, OnVorlAusw4)
	ON_BN_CLICKED(IDC_EDIT_5, OnBnClickedEdit5)
	ON_BN_CLICKED(IDC_VORL_AUSW_5, OnVorlAusw5)
	ON_BN_CLICKED(IDC_EDIT_6, OnBnClickedEdit6)
	ON_BN_CLICKED(IDC_VORL_AUSW_6, OnVorlAusw6)

END_MESSAGE_MAP()

CAlterOrderProp::CAlterOrderProp(CWnd* pParent /*=NULL*/)
	: CDialog(CAlterOrderProp::IDD, pParent)
	, v_schritt1(_T(""))
	, v_schritt2(_T(""))
	, v_schritt4(_T(""))
{
}

CAlterOrderProp::~CAlterOrderProp()
{
}

void CAlterOrderProp::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_SCHRITT1, v_schritt1);
	DDX_Text(pDX, IDC_SCHRITT2, v_schritt2);
	DDX_Text(pDX, IDC_SCHRITT4, v_schritt4);

	DDX_Text(pDX, IDC_MAILVORLAGEHAENDLER, m_mailhaendler);
	DDX_Text(pDX, IDC_MAILVORLAGEKUNDE, m_mailkunde);
	DDX_Text(pDX, IDC_BETREFF, m_betreff);
}

BOOL CAlterOrderProp::OnInitDialog()
{
	UpdateData(false);
	m_actiontempl ="";
	return TRUE;  // Geben Sie TRUE zurück, außer ein Steuerelement soll den Fokus erhalten
}

void CAlterOrderProp::OnVorlAusw1()
{
	UpdateData(true);
	CFileDialogs fd;
	fd.DoDlgHTML(pISTOOLDOC->m_shop.m_Catalog,&v_schritt1);
	UpdateData(FALSE);
}

void CAlterOrderProp::OnVorlAusw2()
{
	UpdateData(true);
	CFileDialogs fd;
	fd.DoDlgHTML(pISTOOLDOC->m_shop.m_Catalog,&v_schritt2);
	UpdateData(FALSE);
}

void CAlterOrderProp::OnVorlAusw3()
{
	UpdateData(true);
	CFileDialogs fd;
	fd.DoDlgHTML(pISTOOLDOC->m_shop.m_Catalog,&m_mailhaendler);
	UpdateData(FALSE);
}

void CAlterOrderProp::OnVorlAusw4()
{
	UpdateData(true);
	CFileDialogs fd;
	fd.DoDlgHTML(pISTOOLDOC->m_shop.m_Catalog,&m_mailkunde);
	UpdateData(FALSE);
}

void CAlterOrderProp::OnVorlAusw5()
{
	UpdateData(true);
	CFileDialogs fd;
	fd.DoDlgHTML(pISTOOLDOC->m_shop.m_Catalog,&m_actiontempl);
	UpdateData(FALSE);
}

void CAlterOrderProp::OnVorlAusw6()
{
	UpdateData(true);
	CFileDialogs fd;
	fd.DoDlgHTML(pISTOOLDOC->m_shop.m_Catalog,&v_schritt4);
	UpdateData(FALSE);
}

void CAlterOrderProp::OnBnClickedEdit1()
{
	UpdateData(true);
	CUtil::EditFile(pISTOOLDOC->m_shop.m_Catalog + "\\" + v_schritt1);
}

void CAlterOrderProp::OnBnClickedEdit2()
{
	UpdateData(true);
	CUtil::EditFile(pISTOOLDOC->m_shop.m_Catalog + "\\" + v_schritt2);
}

void CAlterOrderProp::OnBnClickedEdit3()
{
	UpdateData(true);
	CUtil::EditFile(pISTOOLDOC->m_shop.m_Catalog + "\\" + m_mailhaendler);
}

void CAlterOrderProp::OnBnClickedEdit4()
{
	UpdateData(true);
	CUtil::EditFile(pISTOOLDOC->m_shop.m_Catalog + "\\" + m_mailkunde);
}

void CAlterOrderProp::OnBnClickedEdit5()
{
	UpdateData(true);
	CUtil::EditFile(pISTOOLDOC->m_shop.m_Catalog + "\\" + m_actiontempl);
}

void CAlterOrderProp::OnBnClickedEdit6()
{
	UpdateData(true);
	CUtil::EditFile(pISTOOLDOC->m_shop.m_Catalog + "\\" + v_schritt4);
}


