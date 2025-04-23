// ItemDlg.cpp : implementation file
//

#include "stdafx.h"
#include "istool.h"
#include "util.h"
#include "ItemDlg.h"
#include "CatObj.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CItemDlg dialog


CItemDlg::CItemDlg(CItem* p,int myID, CWnd* pParent /*=NULL*/)
	: CDialog(myID, pParent)
{
	item = p;
	//{{AFX_DATA_INIT(CItemDlg)
	m_description = _T("");
	m_idnr = _T("");
	m_picture = _T("");
	m_price = _T("");
	m_ergaenz1 = _T("");
	m_ergaenz2 = _T("");
	//}}AFX_DATA_INIT

	m_description = item->GetDescription();
	m_idnr = item->GetIdNr();
	m_picture = item->GetPicture();
	m_price = item->GetPrice();

}


void CItemDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemDlg)
	DDX_Control(pDX, IDC_STEUERSATZ, m_steuersatz);
	DDX_Text(pDX, IDC_DESCRIPTION, m_description);
	DDX_Text(pDX, IDC_IDNR, m_idnr);
	DDX_Text(pDX, IDC_PICTURE, m_picture);
	DDX_Text(pDX, IDC_PRICE, m_price);
	DDX_Text(pDX, IDC_DESCRIPTION2, m_ergaenz1);
	DDX_Text(pDX, IDC_DESCRIPTION3, m_ergaenz2);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CItemDlg, CDialog)
	//{{AFX_MSG_MAP(CItemDlg)
	ON_BN_CLICKED(IDC_BILD_AUSW, OnBildAusw)
	ON_BN_CLICKED(IDC_EDITBILD, OnEditbild)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CItemDlg message handlers

void CItemDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

void CItemDlg::OnOK() 
{
	CDialog::OnOK();
    item->setDescription(m_description);
	// TestIdNr TODO
	item->setIdNr(m_idnr);
	item->setPicture(m_picture);
	item->setPrice(m_price);
}

void CItemDlg::OnBildAusw() 
{
	UpdateData();
	char *filter ="compuserve Bitmap (*.gif)|*.gif|JEPG Bilddatei (*.jpg;*.jepg)|*.jpg; *.jepg|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz + "\\*.gif",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);
//	CFileIconDlg fd(TRUE,NULL,m_VorlagenVerz + "\\*.gif",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	if (fd.DoModal() == IDOK)
		m_picture=CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);
	UpdateData(FALSE);
}

void CItemDlg::OnEditbild() 
{
	// TODO: Code für die Behandlungsroutine der Steuerelement-Benachrichtigung hier einfügen
	
}
