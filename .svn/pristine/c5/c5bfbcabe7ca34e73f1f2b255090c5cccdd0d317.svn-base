// DbOptions.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "catobj.h"
#include "synonym.h"
#include "CatAttrib.h"
#include "Shop.h"
#include "DbOptions.h"
#include "IstoolDoc.h"
#include ".\dboptions.h"
#include "util.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDbOptions 


CDbOptions::CDbOptions()
	: CPropertyPage(CDbOptions::IDD)
{
	//{{AFX_DATA_INIT(CDbOptions)
	m_delcntloc = 0;
	m_delcnt = 0;
	m_autoprefix = FALSE;
	//}}AFX_DATA_INIT
}


void CDbOptions::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDbOptions)
	DDX_Control(pDX, IDC_DBVEND_LOC, m_dbvend_loc);
	DDX_Control(pDX, IDC_DBVEND, m_dbvend);
	DDX_Text(pDX, IDC_DELCNTLOC, m_delcntloc);
	DDX_Text(pDX, IDC_DELCNT, m_delcnt);
	DDX_Check(pDX, IDC_BWEGDATEN_NAE, m_bwegdaten_naendern);
	DDX_Check(pDX, IDC_AUTOPREFIX, m_autoprefix);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDbOptions, CPropertyPage)
	//{{AFX_MSG_MAP(CDbOptions)
	ON_BN_CLICKED(IDC_DODEL, OnDodel)
	ON_BN_CLICKED(IDC_DODELLOC, OnDodelloc)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_AUTOPREFIX, OnBnClickedAutoprefix)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CDbOptions 

BOOL CDbOptions::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	DelCount();
	m_dbvend.SetCurSel(sel_dbvend);
	m_dbvend_loc.SetCurSel(sel_dbvend_loc);
	enablePrefixPreview(m_autoprefix);

	UpdateData(false);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CDbOptions::DelCount() {
		m_delcntloc = 0;
		m_delcnt = 0;
		CDelItem* i= CDelItem::root;
		while (i) {
			if (i->remote) ++m_delcnt;
			if (i->local) ++m_delcntloc;
			i=i->next;
		}
		CDelItemEx* ie= CDelItemEx::root;
		while (ie) {
			if (ie->remote) ++m_delcnt;
			if (ie->local) ++m_delcntloc;
			ie=ie->next;
		}
		CDelSItem* s= CDelSItem::root;
		while (s) {
			if (s->remote) ++m_delcnt;
			if (s->local) ++m_delcntloc;
			s=s->next;
		}
		CDelSItemEx* sex= CDelSItemEx::root;
		while (sex) {
			if (sex->remote) ++m_delcnt;
			if (sex->local) ++m_delcntloc;
			sex=sex->next;
		}
		CDelUser* u= CDelUser::root;
		while (u) {
			if (u->remote) ++m_delcnt;
			if (u->local) ++m_delcntloc;
			u=u->next;
		}
		CDelKip* k= CDelKip::root;
		while (k) {
			if (k->remote) ++m_delcnt;
			if (k->local) ++m_delcntloc;
			k=k->next;
		}
		CDelAddress* d = CDelAddress::root;
		while (d) {
			if (d->remote) ++m_delcnt;
			if (d->local) ++m_delcntloc;
			d=d->next;
		}
		CDelHaendlerAufschlag* ha= CDelHaendlerAufschlag::root;
		while (ha) {
			if (ha->remote) ++m_delcnt;
			if (ha->local) ++m_delcntloc;
			ha=ha->next;
		}
		CDelAufschlag* a= CDelAufschlag::root;
		while (a) {
			if (a->remote) ++m_delcnt;
			if (a->local) ++m_delcntloc;
			a=a->next;
		}
		CDelOrderItem* oi= CDelOrderItem::root;
		while (oi) {
			if (oi->remote) ++m_delcnt;
			if (oi->local) ++m_delcntloc;
			oi=oi->next;
		}
		CDelHaendler* h= CDelHaendler::root;
		while (h) {
			if (h->remote) ++m_delcnt;
			if (h->local) ++m_delcntloc;
			h=h->next;
		}
		CDelFormObj* f= CDelFormObj::root;
		while (f) {
			if (f->remote) ++m_delcnt;
			if (f->local) ++m_delcntloc;
			f=f->next;
		}
		CDelPage* p= CDelPage::root;
		while (p) {
			if (p->remote) ++m_delcnt;
			if (p->local) ++m_delcntloc;
			p=p->next;
		}
		CDelPageEx* pe= CDelPageEx::root;
		while (pe) {
			if (pe->remote) ++m_delcnt;
			if (pe->local) ++m_delcntloc;
			pe=pe->next;
		}
		CDelSynonym* syn = CDelSynonym::root;
		while(syn) {
			if (syn->remote) ++m_delcnt;
			if (syn->local) ++m_delcntloc;
			syn=syn->next;
		}

		// Listen
		{
			POSITION pos = pISTOOLDOC->myDelAListList.GetHeadPosition();
			while (pos) {
				CDelAList* obj = pISTOOLDOC->myDelAListList.GetAt(pos);
				if (obj->remote) ++m_delcnt;
				if (obj->local) ++m_delcntloc;
				pISTOOLDOC->myDelAListList.GetNext(pos);
			}
		}
}


int CDbOptions::DoModal() 
{
	return CPropertyPage::DoModal();
}


BOOL CDbOptions::OnKillActive() {
	UpdateData();
	sel_dbvend = m_dbvend.GetCurSel();
	sel_dbvend_loc = m_dbvend_loc.GetCurSel();

	return CPropertyPage::OnKillActive();
}

void CDbOptions::OnOk() {
	if (::IsWindow(m_hWnd)) {
		UpdateData();
		sel_dbvend = m_dbvend.GetCurSel();
		sel_dbvend_loc = m_dbvend_loc.GetCurSel();
	}
}


void CDbOptions::OnDodel() 
{
	if (IDOK == AfxMessageBox("Achtung möglicherweise ist der Inhalt der Datenbank\nnicht mehr identisch, wenn Sie diese Operation durchführen.\nEs wird empfohlen die Datenbank neu anzulegen.\n",MB_OKCANCEL)) {
	    pdoc->DelReset();
		DelCount();
	}
	UpdateData(false);
}

void CDbOptions::OnDodelloc() 
{
	if (IDOK == AfxMessageBox("Achtung möglicherweise ist der Inhalt der Datenbank\nnicht mehr identisch, wenn Sie diese Operation durchführen.\nEs wird empfohlen die Datenbank neu anzulegen.\n",MB_OKCANCEL)) {
		pdoc->DelResetLokal();
		DelCount();
	}
	UpdateData(false);
}

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDbOptions2 


CDbOptions2::CDbOptions2()
	: CPropertyPage(CDbOptions2::IDD)
	, dra_orders(FALSE) , dra_user(FALSE), dra_items(FALSE), dra_pages(FALSE), dra_lists(FALSE), dra_address(FALSE),dra_kip(FALSE) 
	, m_online_daten_einlesen(FALSE)
{
	//{{AFX_DATA_INIT(CDbOptions2)
	m_e1lang = FALSE;
	m_e2lang = FALSE;
	m_e3lang = FALSE;
	m_e4lang = FALSE;
	//}}AFX_DATA_INIT
}


void CDbOptions2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDbOptions2)
	DDX_Check(pDX, IDC_CHECK1, m_e1lang);
	DDX_Check(pDX, IDC_CHECK2, m_e2lang);
	DDX_Check(pDX, IDC_CHECK3, m_e3lang);
	DDX_Check(pDX, IDC_CHECK4, m_e4lang);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_CHECK_DRA1, dra_orders);
	DDX_Check(pDX, IDC_CHECK_DRA2, dra_user);
	DDX_Check(pDX, IDC_CHECK_DRA3, dra_items);
	DDX_Check(pDX, IDC_CHECK_DRA4, dra_pages);
	DDX_Check(pDX, IDC_CHECK_DRA5, dra_lists);
	DDX_Check(pDX, IDC_CHECK_DRA6, dra_address);
	DDX_Check(pDX, IDC_CHECK_DRAKIP, dra_kip);
	DDX_Check(pDX, IDC_CHECK10, m_online_daten_einlesen);
}


BEGIN_MESSAGE_MAP(CDbOptions2, CPropertyPage)
	//{{AFX_MSG_MAP(CDbOptions2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CDbOptions22 

BOOL CDbOptions2::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();

	if (CUtil::IsLicenseRangeValid(
			pISTOOLDOC->m_shop.WebServer,
			pISTOOLDOC->m_shop.LicenseKey, 
			999999)
		) {
			GetDlgItem(IDC_CHECK_DRA3)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK_DRA4)->EnableWindow(TRUE);
			GetDlgItem(IDC_CHECK_DRA5)->EnableWindow(TRUE);
	}

	UpdateData(false);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}




int CDbOptions2::DoModal() 
{
	return CPropertyPage::DoModal();
}

BOOL CDbOptions2::OnKillActive() {

	UpdateData(TRUE);
	// Daten zwischenspeichern
/*	pdoc->m_shop.dra_orders= dra_orders;
	pdoc->m_shop.dra_user  = dra_user;
	pdoc->m_shop.dra_items = dra_items;
	pdoc->m_shop.dra_pages = dra_pages;
	pdoc->m_shop.dra_lists = dra_lists; */

	return CPropertyPage::OnKillActive();
}

void CDbOptions2::OnOk() {
	if (::IsWindow(m_hWnd)) UpdateData(TRUE);
}

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDbOptions3 


CDbOptions3::CDbOptions3()
	: CPropertyPage(CDbOptions3::IDD)
{
	//{{AFX_DATA_INIT(CDbOptions3)
	m_protokoll = FALSE;
	//}}AFX_DATA_INIT
}


void CDbOptions3::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDbOptions3)
	DDX_Control(pDX, IDC_VERBOSE, m_verbose_ctrl);
	DDX_Check(pDX, IDC_Protokoll, m_protokoll);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDbOptions3, CPropertyPage)
	//{{AFX_MSG_MAP(CDbOptions3)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CDbOptions3 

BOOL CDbOptions3::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	m_verbose_ctrl.SetCurSel(selected);

	UpdateData(false);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}




int CDbOptions3::DoModal() 
{
	return CPropertyPage::DoModal();
}


BOOL CDbOptions3::OnKillActive() {
	UpdateData(TRUE);
	
	selected = m_verbose_ctrl.GetCurSel();

	return CPropertyPage::OnKillActive();
}

void CDbOptions3::OnOk() {
	if (::IsWindow(m_hWnd)) {
		UpdateData();
		selected = m_verbose_ctrl.GetCurSel();
	}
}



void CDbOptions::OnBnClickedAutoprefix()
{
	UpdateData();
	enablePrefixPreview(m_autoprefix);
}

#include "util.h"
void CDbOptions::enablePrefixPreview(BOOL bEnable)
{
	if (bEnable) {
		CString pre = CUtil::GetTablePrefix(pdoc,TRUE);
		GetDlgItem(IDC_EDIT_PREFIX)->SetWindowText(pre);
	} else {
		GetDlgItem(IDC_EDIT_PREFIX)->SetWindowText("");
	}	
}
