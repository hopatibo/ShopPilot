// ItemExPage1.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "catobj.h"
#include "catattrib.h"
#include "ItemExPage1.h"
#include "ItemExSheet.h"
#include ".\itemexpage1.h"
#include "istooldoc.h"
#include "itemvarexdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


IMPLEMENT_DYNCREATE(CItemExPage1, CPropertyPage)
IMPLEMENT_DYNCREATE(CItemExPage2, CPropertyPage)
IMPLEMENT_DYNCREATE(CItemExPage3, CPropertyPage)


/////////////////////////////////////////////////////////////////////////////
// PropertyPage CItemExPage1 


CItemExPage1::CItemExPage1() : CPropertyPageExt(CItemExPage1::IDD)
{
	//{{AFX_DATA_INIT(CItemExPage1)
	m_nichtanzeigen = FALSE;
	m_orginalbenutzen = FALSE;
	m_preis = _T("");
	m_stafp1 = _T("");
	m_stafp2 = _T("");
	m_stafp3 = _T("");
	m_stafp4 = _T("");
	m_stafm1 = _T("");
	m_stafm2 = _T("");
	m_stafm3 = _T("");
	m_stafm4 = _T("");
	m_bestellnr = _T("");
	//}}AFX_DATA_INIT
}


void CItemExPage1::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemExPage1)
	DDX_Check(pDX, IDC_NICHTANZEIGEN, m_nichtanzeigen);
	DDX_Check(pDX, IDC_ORIGNALBENUTZEN, m_orginalbenutzen);
	DDX_Text(pDX, IDC_PREIS, m_preis);
	DDX_Text(pDX, IDC_STAFP1, m_stafp1);
	DDX_Text(pDX, IDC_SATFP2, m_stafp2);
	DDX_Text(pDX, IDC_SATFP3, m_stafp3);
	DDX_Text(pDX, IDC_STAFP4, m_stafp4);
	DDX_Text(pDX, IDC_STAFM1, m_stafm1);
	DDX_Text(pDX, IDC_STAFM2, m_stafm2);
	DDX_Text(pDX, IDC_STAFM3, m_stafm3);
	DDX_Text(pDX, IDC_STAFM4, m_stafm4);
	DDX_Text(pDX, IDC_BESTELLNR, m_bestellnr);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CItemExPage1, CDialog)
	//{{AFX_MSG_MAP(CItemExPage1)
	ON_EN_CHANGE(IDC_DESCRIPTION, OnChange)
	ON_EN_CHANGE(IDC_PREIS, OnChange)
	ON_EN_CHANGE(IDC_BESTELLNR, OnChange)
	ON_EN_CHANGE(IDC_STAFM1, OnChange)
	ON_EN_CHANGE(IDC_STAFM2, OnChange)
	ON_EN_CHANGE(IDC_STAFM3, OnChange)
	ON_EN_CHANGE(IDC_STAFM4, OnChange)
	ON_EN_CHANGE(IDC_STAFP1, OnChange)
	ON_EN_CHANGE(IDC_SATFP2, OnChange)
	ON_EN_CHANGE(IDC_SATFP3, OnChange)
	ON_EN_CHANGE(IDC_STAFP4, OnChange)
	ON_EN_CHANGE(IDC_NICHTANZEIGEN,OnChange)
	ON_EN_CHANGE(IDC_ORIGNALBENUTZEN,OnChange)
	ON_BN_CLICKED(IDC_NICHTANZEIGEN, OnNichtanzeigen)
	ON_BN_CLICKED(IDC_ORIGNALBENUTZEN, OnOrignalbenutzen)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CItemExPage1::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CItemExPage1::EnableDialog(BOOL show) {
	if (!show) {
				GetDlgItem(IDC_PREIS)->EnableWindow(FALSE);
				GetDlgItem(IDC_BESTELLNR)->EnableWindow(FALSE);
				GetDlgItem(IDC_STAFM1)->EnableWindow(FALSE);
				GetDlgItem(IDC_STAFM2)->EnableWindow(FALSE);
				GetDlgItem(IDC_STAFM3)->EnableWindow(FALSE);
				GetDlgItem(IDC_STAFM4)->EnableWindow(FALSE);
				GetDlgItem(IDC_STAFP1)->EnableWindow(FALSE);
				GetDlgItem(IDC_SATFP2)->EnableWindow(FALSE);
				GetDlgItem(IDC_SATFP3)->EnableWindow(FALSE);
				GetDlgItem(IDC_STAFP4)->EnableWindow(FALSE);
	} else {
				GetDlgItem(IDC_PREIS)->EnableWindow(TRUE);
				GetDlgItem(IDC_BESTELLNR)->EnableWindow(TRUE);
				GetDlgItem(IDC_STAFM1)->EnableWindow(TRUE);
				GetDlgItem(IDC_STAFM2)->EnableWindow(TRUE);
				GetDlgItem(IDC_STAFM3)->EnableWindow(TRUE);
				GetDlgItem(IDC_STAFM4)->EnableWindow(TRUE);
				GetDlgItem(IDC_STAFP1)->EnableWindow(TRUE);
				GetDlgItem(IDC_SATFP2)->EnableWindow(TRUE);
				GetDlgItem(IDC_SATFP3)->EnableWindow(TRUE);
				GetDlgItem(IDC_STAFP4)->EnableWindow(TRUE);
	}
}

void CItemExPage1::ResizeCtrls(int width,int height)
{
}

BOOL CItemExPage1::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	
	// wird bei Create aufgerufen hop 16.02.04
	// deshalb Abfrage auf NULL
	if (m_ps->m_pitem)
		EnableDialog(!m_ps->m_pitem->GetLink());
	else
		EnableDialog(FALSE);


	return status;
}

BOOL CItemExPage1::OnKillActive() 
{
	UpdateData(TRUE);
	return TRUE;
}


void CItemExPage1::OnChange() 
{
	UpdateData(TRUE);
	SetModified();
}


void CItemExPage1::OnNichtanzeigen() 
{
	UpdateData(TRUE);
	SetModified();
}

void CItemExPage1::OnOrignalbenutzen() 
{
	UpdateData(TRUE);
	SetModified();
}



/////////////////////////////////////////////////////////////////////////////
// PropertyPage CItemExPage2 Benutzerdefinierte Datenfelder

CItemExPage2::CItemExPage2() : CPropertyPageExt(CItemExPage2::IDD)
{
	m_pBuffer = NULL;
	m_bLoaded = FALSE;
	m_list1.SetModifiedFlag(&m_bLoaded);
}

CItemExPage2::~CItemExPage2()
{
}

BEGIN_MESSAGE_MAP(CItemExPage2, CPropertyPageExt)
	//{{AFX_MSG_MAP(CItemExPage2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


BOOL CItemExPage2::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_list1.m_VorlagenVerz = m_ps->m_VorlagenVerz;
	m_list1.Initial("Name", 80, "Wert", 280);

/*	POSITION p = item->itemexroot->extra_attrib_data.GetHeadPosition();
	while(p) { // für alle Data Einträge
		CCatAttribData * ad = item->itemexroot->extra_attrib_data.GetAt(p);
        //index abspeichern
		m_list1.AddItem(ad->np->name,ad->GetValue(),FPSPROPERTYITEMTYPE_TEXT);
		item->itemexroot->extra_attrib_data.GetNext(p);
	}*/
	return TRUE;  // return TRUE unless you set the focus to a control
                 // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben

}

void CItemExPage2::EnableDialog(BOOL show) {
	m_list1.DeleteAllItems();

	int i = 0;
	CNVBuffer *p;
	p = m_pBuffer;
	while(p) {
        if (p->ad->np->datatype == CCatAttribName::BDD_TEXTNUM)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_TEXT, 0, (void*) p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEHTML)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_FILE_HTML, 0, (void*) p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEIMG)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_FILE_IMG, 0, (void*) p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_FILEMEDIA)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_FILE_MEDIA, 0, (void*) p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_DATE)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_DATE, 0, (void*) p->ad);
        if (p->ad->np->datatype == CCatAttribName::BDD_TEXTLONG)
			m_list1.AddItem(p->ad->np->name,p->ad->GetValue(),FPSPROPERTYITEMTYPE_TEXTLONG, 0, (void*) p->ad);
		++i;
		p = p->next;
	}	
	if (!show) {
		m_list1.EnableWindow(false);
	} else {
		m_list1.EnableWindow(true);
	}
}

void CItemExPage2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPageExt::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemExPage2)
	DDX_Control(pDX, IDC_LIST1, m_list1);
	//}}AFX_DATA_MAP
}


void CItemExPage2::BuildBufferFromCtrl()
{
	CNVBuffer::DeleteBuffer(&m_pBuffer);
	for (int i = 0; i < m_list1.GetItemCount(); i++) {
		CString Name,Value;
		void* dummy;
		void* param;
		OPERATION_TYPE dummy_ot;
		m_list1.GetData(i,dummy_ot, Name, Value, dummy,param);
		CNVBuffer::AddBuffer(&m_pBuffer,Value,(CCatAttribData*) param);	
	}

}

BOOL CItemExPage2::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	
	if (m_ps->m_pitem)
		EnableDialog(!m_ps->m_pitem->GetLink());
	else
		EnableDialog(FALSE);


	return status;
}

void CItemExPage2::ResizeCtrls(int width, int height )
{
	CWnd* d1 = GetDlgItem(IDC_LIST1);
	ASSERT(d1);

	CRect pr;
	GetWindowRect(pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width, pr.top + height);
	d1->MoveWindow(&pr);
}


// Buffer ins Item schreiben
void CItemExPage2::SaveData()
{	
	CNVBuffer *p;

	if (m_ps->GetActivePage() == this) {
		BuildBufferFromCtrl();
	}

	p= m_pBuffer;

	if (!LINK(item)->itemexroot->extra_attrib_data.IsEmpty()) {
		POSITION pos = LINK(item)->itemexroot->extra_attrib_data.GetHeadPosition();
		while(pos && p) { // für alle Data Einträge
			CCatAttribData *ad = LINK(item)->itemexroot->extra_attrib_data.GetAt(pos);
			ad->SetValue(p->value,LINK(item)->itemexroot);
			p = p->next;
			LINK(item)->itemexroot->extra_attrib_data.GetNext(pos);
		}
	}
}



void CItemExPage2::SetInitialBuffer()
{
	CNVBuffer::DeleteBuffer(&m_pBuffer);
	CNVBuffer *p, *np;

	POSITION pos = LINK(item)->itemexroot->extra_attrib_data.GetHeadPosition();
	while(pos) { // für alle Data Einträge
		CCatAttribData * ad = LINK(item)->itemexroot->extra_attrib_data.GetAt(pos);
		np = new CNVBuffer;
		if (m_pBuffer) {
			p->next = np;
			p = np;
		} else { // erstes Element
			(m_pBuffer) = np;
			p = np;
		}
		p->value = ad->GetValue();
		p->ad = ad;
		LINK(item)->itemexroot->extra_attrib_data.GetNext(pos);
	}
}



BOOL CItemExPage2::OnKillActive() 
{
	BuildBufferFromCtrl();
	return CPropertyPageExt::OnKillActive();
}

BOOL CItemExPage2::IsModified() 
{
	if (m_hWnd)
		if (m_bLoaded) { //nur wenn Artikel geladen

			if (m_ps->GetActivePage() == this) {
				BuildBufferFromCtrl();
			}
			if (!m_pBuffer) return FALSE;
			if (CNVBuffer::AreListsEuqal(&(LINK(item)->itemexroot->extra_attrib_data),m_pBuffer))
				return FALSE;
			return TRUE;
		} 
	return FALSE;
}

/////////////////////////////////////////////////////////////////////////////
// PropertyPage CItemExPage3 Varianten

CItemExPage3::CItemExPage3() : CPropertyPageExt(CItemExPage3::IDD)
{
	
}

CItemExPage3::~CItemExPage3()
{
}

BEGIN_MESSAGE_MAP(CItemExPage3, CPropertyPageExt)
	//{{AFX_MSG_MAP(CItemExPage3)
	//}}AFX_MSG_MAP
	ON_NOTIFY(NM_DBLCLK, IDC_LIST1, OnNMDblclkList1)
END_MESSAGE_MAP()


BOOL CItemExPage3::OnInitDialog() 
{
	CDialog::OnInitDialog();
	LV_COLUMN aColumn;
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Artikel-Nr.";
	aColumn.iSubItem = -1;
	m_list1.InsertColumn(0,&aColumn);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="Preis";
	aColumn.iSubItem = 1;
	m_list1.InsertColumn(1,&aColumn);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 150;
	aColumn.pszText="Beschreibung";
	aColumn.iSubItem = 2;
	m_list1.InsertColumn(2,&aColumn);
	return TRUE;  // return TRUE unless you set the focus to a control
	                // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CItemExPage3::EnableDialog(BOOL show) {
	m_list1.DeleteAllItems();

	if (show && item) {
		CSubItem *su = item->GetSubItem();
		int i = 0;
		while (su) {
			insertSubItem(su->subitemexroot, i, su->GetIdNr());
			su=su->GetNext();
			i++;
		}
	}

	if (!show) {
		m_list1.EnableWindow(false); 		
	} else {
		m_list1.EnableWindow(true); 		
	}
}

void CItemExPage3::insertSubItem(CSubItemEx * p, int position, CString id)
{
	LV_ITEM aListItem; 
	CString t;

	aListItem.iImage = 1;
	aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
	
	t = id;
	aListItem.pszText = t.GetBuffer(256); 
	aListItem.iItem = position;
	aListItem.iSubItem= 0;
	m_list1.InsertItem(&aListItem);

	aListItem.mask =(LVIF_TEXT);
	t = p->GetPrice();
	aListItem.pszText = t.GetBuffer(256);
	aListItem.iSubItem= 1;
	m_list1.SetItem(&aListItem);

	t = p->GetDescription();
	aListItem.pszText = t.GetBuffer(256);
	aListItem.iSubItem= 2;
	m_list1.SetItem(&aListItem);

	m_list1.SetItemData(position, (DWORD_PTR)p);
}


void CItemExPage3::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPageExt::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemExPage3)
	DDX_Control(pDX, IDC_LIST1, m_list1);
	//}}AFX_DATA_MAP
}


void CItemExPage3::OnOK() 
{
	CPropertyPageExt::OnOK();
}


void CItemExPage3::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_LIST1);
	ASSERT(d1);

	CRect pr;
	GetWindowRect(pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width, pr.top + height);
	d1->MoveWindow(&pr);
}

BOOL CItemExPage3::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	
	if (m_ps->m_pitem)
		EnableDialog(!m_ps->m_pitem->GetLink());
	else
		EnableDialog(FALSE);

	return status;
}

void CItemExPage3::OnNMDblclkList1(NMHDR *pNMHDR, LRESULT *pResult)
{
	if (item) {
		int index = m_list1.GetNextItem(-1,LVNI_FOCUSED); 
		if (index >= 0) {
			CSubItemEx* sit = (CSubItemEx*) m_list1.GetItemData(index);
			if (sit) {
				CItemVarExDlg ivd(sit); 
				if (IDOK==ivd.DoModal()) {
					pISTOOLDOC->SetModifiedFlag(TRUE);
					SetModified();
					EnableDialog(TRUE); // Liste neu aufbauen
				}
			}
		}
	}
	*pResult = 0;
}
