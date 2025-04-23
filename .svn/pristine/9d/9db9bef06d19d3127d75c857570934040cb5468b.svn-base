// OrderHaendlerPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderHaendlerPg.h"
#include "Shop.h"
#include <stdio.h>
#include <process.h>
#include "FileDialogs.h"
#include "HaendlerEigenDlg.h"
#include "IstoolDoc.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite COrderHaendlerPg 

IMPLEMENT_DYNCREATE(COrderHaendlerPg, CPropertyPage)

COrderHaendlerPg::COrderHaendlerPg(CIstoolDoc *d) : CPropertyPage(COrderHaendlerPg::IDD)
{
	pdoc = d;
	myImageList.Create( IDB_HAENDLERLIST, 16, 1, RGB(255,255,255) );
}

COrderHaendlerPg::~COrderHaendlerPg()
{
}


void COrderHaendlerPg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHaendlerDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier DDX- und DDV-Aufrufe ein
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(COrderHaendlerPg, CDialog)
	//{{AFX_MSG_MAP(COrderHaendlerPg)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	ON_NOTIFY(NM_DBLCLK, IDC_HAENDLERLISTE, OnDblclkHaendlerliste)
	ON_BN_CLICKED(IDC_LOESCHEN, OnLoeschen)
	ON_BN_CLICKED(IDC_STANDARD, OnStandard)
	ON_NOTIFY(NM_CLICK, IDC_HAENDLERLISTE, OnClickHaendlerliste)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL COrderHaendlerPg::OnInitDialog() 
{

	CDialog::OnInitDialog();

	mylist = (CListCtrl*) GetDlgItem(IDC_HAENDLERLISTE);
	mylist->SetImageList( &myImageList, LVSIL_SMALL );

	LV_COLUMN aColumn;
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Name";
	aColumn.iSubItem = -1;
	mylist->InsertColumn(0,&aColumn);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 30;
	aColumn.pszText="Standard";
	aColumn.iSubItem = 1;
	mylist->InsertColumn(1,&aColumn);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="Identifikation";
	aColumn.iSubItem = 2;
	mylist->InsertColumn(2,&aColumn);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 150;
	aColumn.pszText="Beschreibung";
	aColumn.iSubItem = 3;
	mylist->InsertColumn(3,&aColumn);

	// neu Icon
	LV_ITEM aListItem;
	aListItem.iImage = 0;
	aListItem.cchTextMax = 40;
	aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
	aListItem.pszText = "Händler neu";
	aListItem.iItem = 0;
	aListItem.iSubItem= 0;
	aListItem.lParam= (long) 0;
	mylist->InsertItem(&aListItem);

	// Alle HaendlerData Einfügen
	if (!pdoc->myhaendlerlist.IsEmpty()) {
		POSITION p = pdoc->myhaendlerlist.GetHeadPosition();
		int i = 1;
		while (p) {
			CHaendlerData *hd = pdoc->myhaendlerlist.GetAt(p);
			insertHaendler(hd,i);
			++i;
			pdoc->myhaendlerlist.GetNext(p);
		}
	}

    (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
    (CButton*)	GetDlgItem(IDC_STANDARD)->EnableWindow(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void COrderHaendlerPg::insertHaendler(CHaendlerData * hd, int position)
{
	LV_ITEM aListItem; 
	CString t;

	aListItem.iImage = 2;
	aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
	
	t = hd->hname;
	aListItem.pszText = t.GetBuffer(256); 
	aListItem.iItem = position;
	aListItem.iSubItem= 0;
	aListItem.lParam= (long) hd;
	mylist->InsertItem(&aListItem);

	aListItem.mask =(LVIF_TEXT);
	if (atoi(hd->standard)) t = "Standard";
	else t ="-";
	aListItem.pszText = t.GetBuffer(256);
	aListItem.iSubItem= 1;
	mylist->SetItem(&aListItem);

	aListItem.mask =(LVIF_TEXT);
	t = hd->hid;
	aListItem.pszText = t.GetBuffer(256);
	aListItem.iSubItem= 2;
	mylist->SetItem(&aListItem);

	t = hd->hzusatz;
	aListItem.pszText = t.GetBuffer(256);
	aListItem.iSubItem= 3;
	mylist->SetItem(&aListItem);
}

void COrderHaendlerPg::updateHaendler(CHaendlerData * hd, int pos)
{
	mylist->SetItemText(pos,0,hd->hname);

	CString t;
	if (atoi(hd->standard)) t = "Standard";
	else t ="-";
	mylist->SetItemText(pos,1,t);
	mylist->SetItemText(pos,2,hd->hid);
	mylist->SetItemText(pos,3,hd->hzusatz);
	mylist->Update(pos);
}


// Eigenschaftendialog
void COrderHaendlerPg::OnDblclkHaendlerliste(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CHaendlerEigenDlg ivd; 
	int index;

	ivd.m_VorlagenVerz = pdoc->m_shop.m_Catalog;
	ivd.m_pdoc = pdoc;
	index = mylist->GetNextItem(-1,LVNI_FOCUSED); 
	if (index >= 0) {
		if (index == 0) { //neu
			if (IDOK==ivd.DoModal()) {
				CHaendlerData* sit = new CHaendlerData;
				sit->Sethname(ivd.m_name);
				sit->Sethzusatz(ivd.m_zusatz);
				CString c; c.Format("%d",ivd.m_ident); 
				sit->Sethid(c);
				sit->Sethemailreply(ivd.m_email_reply);
				sit->Sethemail(ivd.m_email_order);
				sit->Sethhaendler_ack(ivd.m_vorlage_haendler);
				sit->Sethkunde_ack(ivd.m_vorlage_kunde);
				sit->Sethlogo(ivd.m_logo);
				sit->Sethurl_hp(ivd.m_url);
				sit->Sethmsubj(ivd.m_msubj);
				sit->Sethcsubj(ivd.m_csubj);
				sit->SetSubcat(ivd.m_subcatid); 

				if (pdoc->myhaendlerlist.IsEmpty()) sit->Setstandard("1");
				else sit->Setstandard("0");

				insertHaendler(sit,1);
				mylist->SetItemData(1,(long) sit);

				pdoc->myhaendlerlist.AddTail(sit);
				pdoc->SetModifiedFlag(TRUE);
			}
		} else {
			CHaendlerData* sit = (CHaendlerData*) mylist->GetItemData(index);
			ivd.m_name=sit->hname;
			ivd.m_zusatz=sit->hzusatz;
			ivd.m_ident=atoi(sit->hid);
			ivd.m_email_reply=sit->hemailreply;
			ivd.m_email_order=sit->hemail;
			ivd.m_vorlage_haendler=sit->hhaendler_ack.GetFilename();
			ivd.m_vorlage_kunde=sit->hkunde_ack.GetFilename();
			ivd.m_logo=sit->hlogo.GetFilename();
			ivd.m_url=sit->hurl_hp;

			ivd.m_msubj = sit->hmsubj;
			ivd.m_csubj = sit->hcsubj;

			ivd.m_subcatid = sit->subcatid;

			if (IDOK==ivd.DoModal()) {
				sit->Sethname(ivd.m_name);
				sit->Sethzusatz(ivd.m_zusatz);
				CString c; c.Format("%d",ivd.m_ident); 
				sit->Sethid(c);
				sit->Sethemailreply(ivd.m_email_reply);
				sit->Sethemail(ivd.m_email_order);
				sit->Sethhaendler_ack(ivd.m_vorlage_haendler);
				sit->Sethkunde_ack(ivd.m_vorlage_kunde);
				sit->Sethlogo(ivd.m_logo);
				sit->Sethurl_hp(ivd.m_url);
				sit->Sethmsubj(ivd.m_msubj);
				sit->Sethcsubj(ivd.m_csubj);

				sit->SetSubcat(ivd.m_subcatid); 

				updateHaendler(sit,index);
				pdoc->SetModifiedFlag(TRUE);
			}
		}
	}
	*pResult = 0;
}

void COrderHaendlerPg::OnLoeschen() 
{
	POSITION pos = mylist->GetFirstSelectedItemPosition();
	int index    = mylist->GetNextSelectedItem(pos);
	CHaendlerData *si = (CHaendlerData*) mylist->GetItemData(index);

	// do deletion
	CTypedPtrList <CObList, CHaendlerData*> &l = pdoc->myhaendlerlist;
	POSITION p = l.GetHeadPosition();
	CHaendlerData* s;
	while (p) { 
		s = l.GetAt(p);
		if (s==si){
			l.RemoveAt(p);
			delete si; // Deletion avoids memory leak.
			break;
		}
		l.GetNext(p);
	}
	mylist->DeleteItem(index);
	pdoc->SetModifiedFlag(TRUE);
}


void COrderHaendlerPg::OnStandard() 
{
	POSITION pos = mylist->GetFirstSelectedItemPosition();
	int index    = mylist->GetNextSelectedItem(pos);
	CHaendlerData *si = (CHaendlerData*) mylist->GetItemData(index);

	// reset standard
	CTypedPtrList <CObList, CHaendlerData*> &l = pdoc->myhaendlerlist;
	POSITION p = l.GetHeadPosition();
	CHaendlerData* s;
	//zurücksetzen
	while (p) { 
		s = l.GetAt(p);
		s->Setstandard("0");
		l.GetNext(p);
	}
	si->Setstandard("1");

	UpdateAll();

	pdoc->SetModifiedFlag(TRUE);
}


void COrderHaendlerPg::UpdateAll() {
	mylist->DeleteAllItems();

	// neu Icon
	LV_ITEM aListItem;
	aListItem.iImage = 0;
	aListItem.cchTextMax = 40;
	aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
	aListItem.pszText = "Händler neu";
	aListItem.iItem = 0;
	aListItem.iSubItem= 0;
	aListItem.lParam= (long) 0;
	mylist->InsertItem(&aListItem);

	// Alle HaendlerData Einfügen
	if (!pdoc->myhaendlerlist.IsEmpty()) {
		POSITION p = pdoc->myhaendlerlist.GetHeadPosition();
		int i = 1;
		while (p) {
			CHaendlerData *hd = pdoc->myhaendlerlist.GetAt(p);
			insertHaendler(hd,i);
			++i;
			pdoc->myhaendlerlist.GetNext(p);
		}
	}
}



void COrderHaendlerPg::OnClickHaendlerliste(NMHDR* pNMHDR, LRESULT* pResult) 
{
	POSITION pos = mylist->GetFirstSelectedItemPosition();
	if (pos != NULL) {
		int index    = mylist->GetNextSelectedItem(pos);
		if (index) { // 0 ist für neuer Artikel
			 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(TRUE);
			 (CButton*)	GetDlgItem(IDC_STANDARD)->EnableWindow(TRUE);
		}
		else {
			 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
			 (CButton*)	GetDlgItem(IDC_STANDARD)->EnableWindow(FALSE);
		}
	}
	else {
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
	}
	*pResult = 0;
}
