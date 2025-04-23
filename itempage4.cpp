#include "stdafx.h"
#include "ItemPage4.h"

#include "FileDialogs.h"
#include "Istool.h"
#include "ItemSheet.h"
#include "catobj.h"
#include "catattrib.h"
#include "IstoolDoc.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "HTMLEditor/crtview.h"
#include <process.h>

#include "autogenimage.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CItemPage4, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CItemPage4

#include "ItemVarDlg.h"

CItemPage4::CItemPage4() : CPropertyPageExt(CItemPage4::IDD)
{
	//{{AFX_DATA_INIT(CItemPage4)
	//}}AFX_DATA_INIT
	myImageList.Create( IDB_VARLIST, 16, 1, RGB(255,255,255) );
}

CItemPage4::~CItemPage4()
{
}

void CItemPage4::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemPage4)
	DDX_Control(pDX, IDC_VARIANTENLISTE, m_varlist);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CItemPage4, CPropertyPage)
	//{{AFX_MSG_MAP(CItemPage4)
	ON_NOTIFY(NM_DBLCLK, IDC_VARIANTENLISTE, OnDblclkVariantenliste)
	ON_BN_CLICKED(IDC_LOESCHEN, OnLoeschen)
	ON_BN_CLICKED(IDC_UP, OnUp)
	ON_BN_CLICKED(IDC_AB, OnAb)
	ON_NOTIFY(NM_CLICK, IDC_VARIANTENLISTE, OnClickVariantenliste)
	ON_BN_CLICKED(IDC_KOPIEREN, OnKopieren)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



BOOL CItemPage4::OnInitDialog() 
{

	mylist = (CListCtrl*) GetDlgItem(IDC_VARIANTENLISTE);
	mylist->SetImageList( &myImageList, LVSIL_SMALL );

	LV_COLUMN aColumn;
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 80;
	aColumn.pszText="Artikel-Nr.";
	aColumn.iSubItem = -1;
	mylist->InsertColumn(0,&aColumn);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 50;
	aColumn.pszText="Preis";
	aColumn.iSubItem = 1;
	mylist->InsertColumn(1,&aColumn);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 150;
	aColumn.pszText="Beschreibung";
	aColumn.iSubItem = 2;
	mylist->InsertColumn(2,&aColumn);

	//benutzerdef. felder
	POSITION p = CItem::extra_attrib_name.GetHeadPosition();
	int i = 3;
	while (p) {
		CCatAttribName *np = CItem::extra_attrib_name.GetAt(p);
		if ((np->use_in_subitems) && (np->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) 
		{
			aColumn.cx  = 80;
			aColumn.pszText= np->name.GetBuffer(128);
			aColumn.iSubItem = i;
			mylist->InsertColumn(i,&aColumn);
			++i; 
		}
		CItem::extra_attrib_name.GetNext(p);
	}
	CPropertyPage::OnInitDialog();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CItemPage4::EnableDialog(BOOL show) {
	mylist = (CListCtrl*)GetDlgItem(IDC_VARIANTENLISTE);
	mylist->DeleteAllItems();
	
	// neu Icon
	LV_ITEM aListItem;
	aListItem.iImage = 0;
	aListItem.cchTextMax = 40;
	aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
	aListItem.pszText = "Variante neu";
	aListItem.iItem = 0;
	aListItem.iSubItem= 0;
	aListItem.lParam= (long) 0;
	mylist->InsertItem(&aListItem);

	// Alle Subitems Einfügen
	if (m_ps->GetItem()) {
		CSubItem* si = m_ps->GetItem()->GetSubItem();
		int i = 1;
		while (si) {
			insertSubItem(si,i);
			si=si->GetNext();
			++i;
		}
	}

	if (!show) {
		GetDlgItem(IDC_VARIANTENLISTE)->EnableWindow(false); 		
		GetDlgItem(IDC_LOESCHEN)->EnableWindow(false);
		GetDlgItem(IDC_KOPIEREN)->EnableWindow(false);
		GetDlgItem(IDC_UP)->EnableWindow(false);
		GetDlgItem(IDC_AB)->EnableWindow(false);
	} else {
		GetDlgItem(IDC_VARIANTENLISTE)->EnableWindow(true); 		
		GetDlgItem(IDC_LOESCHEN)->EnableWindow(true);
		GetDlgItem(IDC_KOPIEREN)->EnableWindow(true);
		GetDlgItem(IDC_UP)->EnableWindow(true);
		GetDlgItem(IDC_AB)->EnableWindow(true);
	}
}

void CItemPage4::insertSubItem(CSubItem * it, int position)
{
	mylist = (CListCtrl*)GetDlgItem(IDC_VARIANTENLISTE);
	LV_ITEM aListItem; 
	CString t;

	aListItem.iImage = 1;
	aListItem.mask =(LVIF_PARAM|LVIF_TEXT|LVIF_IMAGE);
	
	t = it->GetIdNr();
	aListItem.pszText = t.GetBuffer(256); 
	aListItem.iItem = position;
	aListItem.iSubItem= 0;
	aListItem.lParam= (long) it;
	mylist->InsertItem(&aListItem);

	aListItem.mask =(LVIF_TEXT);
	t = it->GetPrice();
	aListItem.pszText = t.GetBuffer(256);
	aListItem.iSubItem= 1;
	mylist->SetItem(&aListItem);

	t = it->GetDescription();
	aListItem.pszText = t.GetBuffer(256);
	aListItem.iSubItem= 2;
	mylist->SetItem(&aListItem);


	POSITION pd = it->extra_attrib_data.GetHeadPosition();
	while (pd) {
		CCatAttribData *dp = it->extra_attrib_data.GetAt(pd);
		POSITION p = CItem::extra_attrib_name.GetHeadPosition();
		int i = 3;
		while (p) {
			CCatAttribName *np = CItem::extra_attrib_name.GetAt(p);
			if ((np->use_in_subitems) && (np->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) 
			{
				if (dp->np == np) {
					t = it->GetDatabyName(np->name);
					aListItem.pszText = t.GetBuffer(256);
					aListItem.iSubItem= i;
					mylist->SetItem(&aListItem);
				}
				++i; 
			}
			CItem::extra_attrib_name.GetNext(p);
		}
		it->extra_attrib_data.GetNext(pd);
	}
}

void CItemPage4::updateSubItem(CSubItem * it, int pos)
{
	mylist = (CListCtrl*)GetDlgItem(IDC_VARIANTENLISTE);
	mylist->SetItemText(pos,0,it->GetIdNr());
	mylist->SetItemText(pos,1,it->GetPrice());
	mylist->SetItemText(pos,2,it->GetDescription());

	// benutz. def. felder
	POSITION pd = it->extra_attrib_data.GetHeadPosition();
	while (pd) {
		CCatAttribData *dp = it->extra_attrib_data.GetAt(pd);
		POSITION p = CItem::extra_attrib_name.GetHeadPosition();
		int i = 3;
		while (p) {
			CCatAttribName *np = CItem::extra_attrib_name.GetAt(p);
			if ((np->use_in_subitems) && (np->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) 
			{
				if (dp->np == np) {
					mylist->SetItemText(pos,i,it->GetDatabyName(np->name));
				}
				++i; 
			}
			CItem::extra_attrib_name.GetNext(p);
		}
		it->extra_attrib_data.GetNext(pd);
	}
	mylist->Update(pos);
}


// Eigenschaftendialog
void CItemPage4::OnDblclkVariantenliste(NMHDR* pNMHDR, LRESULT* pResult) 
{
	mylist = (CListCtrl*)GetDlgItem(IDC_VARIANTENLISTE);
	int index;
	CSubItem* sit;
	index = mylist->GetNextItem(-1,LVNI_FOCUSED); 
	if (index >= 0) {
		if (index == 0) {
			sit = new CSubItem(&m_pdoc->mysubcatalogs);

			CItemVarDlg ivd(sit); 
			if (IDOK==ivd.DoModal()) {

				// Bei Neuanlage einer Variante werden die vorhandenen Bildverarbeitungseinstellungen übernommen.
				POSITION pos = pISTOOLDOC->myautogenimages.GetHeadPosition();
				while (pos) {
					CAutoGenImage* pScale = pISTOOLDOC->myautogenimages.GetAt(pos);
					CFileObj* pFile = sit->getFileObjByName(pScale->getField());
					if (pFile) {
						pFile->setAutoGenImg(TRUE);
					}
					pISTOOLDOC->myautogenimages.GetNext(pos);
				}

				insertSubItem(sit,1);
				mylist->SetItemData(1,(long) sit);

				CSubItem* firstsit = m_ps->GetItem()->GetSubItem();
				if (firstsit) { //vorher einfügen
					firstsit->SetPrev(sit);
					sit->SetPrev(0);
					sit->SetNext(firstsit);
				} else { //liste noch leer
					sit->SetPrev(0);
					sit->SetNext(0);
				}
				sit->SetParent(m_ps->GetItem()->GetParent());
				m_ps->GetItem()->SetSubItem(sit);
				m_pdoc->mysubitems.AddHead(sit);
				m_pdoc->SetModifiedFlag(TRUE);
				SetModified();
			}
		} else {
			sit = (CSubItem*) mylist->GetItemData(index);

			//setAutoGenImgSrcFile
			// Bei Neuanlage einer Variante werden die vorhandenen Bildverarbeitungseinstellungen übernommen.
			POSITION pos = pISTOOLDOC->myautogenimages.GetHeadPosition();
			while (pos) {
				CAutoGenImage* pScale = pISTOOLDOC->myautogenimages.GetAt(pos);
				CFileObj* pFile = sit->getFileObjByName(pScale->getField());
				if (pFile) {
					pFile->setAutoGenImg(TRUE);
					pFile->setAutoGenImgSrcMD5("");
				}
				pISTOOLDOC->myautogenimages.GetNext(pos);
			}

	 		CItemVarDlg ivd(sit); 
			if (IDOK==ivd.DoModal()) {
				updateSubItem(sit,index);
				m_pdoc->SetModifiedFlag(TRUE);
				SetModified();
			}
		}
		POSITION p = m_pdoc->myitems.GetHeadPosition();
		while(p) {
			CItem*  x = m_pdoc->myitems.GetAt(p); 
			if ((CString)sit->GetIdNr() == (CString)x->GetIdNr()) {
				AfxMessageBox("Artikel-Nr wird mehrfach benutzt.\nKorrigieren Sie die Artikelnummer unbedingt !\nDoppelte Artikel-Nr können zu unerwünschten Ergebnissen führen.",MB_OK | MB_ICONEXCLAMATION);
				break;
			}
			m_pdoc->myitems.GetNext(p);
		}

	}
	*pResult = 0;
}

void CItemPage4::OnLoeschen() 
{
	mylist = (CListCtrl*)GetDlgItem(IDC_VARIANTENLISTE);
	POSITION pos = mylist->GetFirstSelectedItemPosition();
	int index    = mylist->GetNextSelectedItem(pos);
	if (index >= 1) {
		CSubItem *si = (CSubItem*) mylist->GetItemData(index);

		if (si->GetPrev()) 
			(si->GetPrev())->SetNext(si->GetNext());
		if (si->GetNext())
			(si->GetNext())->SetPrev(si->GetPrev());

		if (!si->GetPrev())	m_ps->GetItem()->SetSubItem(si->GetNext());
		// do deletion
		CSubItemList &l = m_pdoc->mysubitems;
		POSITION p = l.GetHeadPosition();
		CSubItem* s;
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
		m_pdoc->SetModifiedFlag(TRUE);
		SetModified();
	}
}

void CItemPage4::OnUp() 
{
	mylist = (CListCtrl*)GetDlgItem(IDC_VARIANTENLISTE);
	POSITION pos = mylist->GetFirstSelectedItemPosition();
	if (pos != NULL) {
		int index    = mylist->GetNextSelectedItem(pos);
		if (index > 1) {
			CSubItem *osi = (CSubItem*) mylist->GetItemData(index);
			CSubItem *rsi = (CSubItem*) mylist->GetItemData(index-1);
			mylist->DeleteItem(index);
			mylist->DeleteItem(index -1);
			insertSubItem(osi,index-1);
			insertSubItem(rsi,index);
			rsi->SetNextModi(osi->GetNext());
			osi->SetPrevModi(rsi->GetPrev());
			osi->SetNextModi(rsi);
			rsi->SetPrevModi(osi);
			if (rsi->GetNext()) (rsi->GetNext())->SetPrevModi(rsi);
			if (osi->GetPrev() == 0) {
				m_ps->GetItem()->SetSubItem(osi);
			} else (osi->GetPrev())->SetNextModi(osi);

			mylist->SetItemState(index-1,LVIS_SELECTED,LVIS_SELECTED); 
			m_pdoc->SetModifiedFlag(TRUE);

			POSITION p = m_pdoc->mysubitems.Find(osi);
			m_pdoc->mysubitems.RemoveAt(p);

			p = m_pdoc->mysubitems.Find(rsi);
			m_pdoc->mysubitems.InsertBefore(p,osi);
			SetModified();

		}
	}
}

void CItemPage4::OnAb() 
{
	mylist = (CListCtrl*)GetDlgItem(IDC_VARIANTENLISTE);
	POSITION pos = mylist->GetFirstSelectedItemPosition();
	if (pos != NULL) {
		int index    = mylist->GetNextSelectedItem(pos);
		if (index >= 1) {
			CSubItem *osi = (CSubItem*) mylist->GetItemData(index);
			if (osi->GetNext()) { //noch nicht Ende
				CSubItem *rsi = (CSubItem*) mylist->GetItemData(index+1);
				mylist->DeleteItem(index);
				mylist->DeleteItem(index);
				insertSubItem(osi,index);
				insertSubItem(rsi,index);
				osi->SetNextModi(rsi->GetNext());
				rsi->SetPrevModi(osi->GetPrev());
				if (rsi->GetNext()) (rsi->GetNext())->SetPrevModi(osi);

				if (!osi->GetPrev()) m_ps->GetItem()->SetSubItem(rsi);
				else (osi->GetPrev())->SetNextModi(rsi);

				rsi->SetNextModi(osi);
				osi->SetPrevModi(rsi);
				++index;

				POSITION p = m_pdoc->mysubitems.Find(osi);
				m_pdoc->mysubitems.RemoveAt(p);

				p = m_pdoc->mysubitems.Find(rsi);
				m_pdoc->mysubitems.InsertAfter(p,osi);
			}
			mylist->SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);
			m_pdoc->SetModifiedFlag(TRUE);
			SetModified();
		}
	}
}

void CItemPage4::OnClickVariantenliste(NMHDR* pNMHDR, LRESULT* pResult) 
{
	mylist = (CListCtrl*)GetDlgItem(IDC_VARIANTENLISTE);
	POSITION pos = mylist->GetFirstSelectedItemPosition();
	if (pos != NULL) {
		int index    = mylist->GetNextSelectedItem(pos);
		if (index) { // 0 ist für neuer Artikel
			 (CButton*)	GetDlgItem(IDC_AB)->EnableWindow(TRUE);
			 (CButton*)	GetDlgItem(IDC_UP)->EnableWindow(TRUE);
			 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(TRUE);
			 (CButton*)	GetDlgItem(IDC_KOPIEREN)->EnableWindow(TRUE);
		}
		else {
			 (CButton*)	GetDlgItem(IDC_AB)->EnableWindow(FALSE);
			 (CButton*)	GetDlgItem(IDC_UP)->EnableWindow(FALSE);
			 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
			 (CButton*)	GetDlgItem(IDC_KOPIEREN)->EnableWindow(FALSE);
		}
	}
	else {
		 (CButton*)	GetDlgItem(IDC_AB)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_UP)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_LOESCHEN)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_KOPIEREN)->EnableWindow(FALSE);
	}
	*pResult = 0;
}

void CItemPage4::OnKopieren() 
{
	mylist = (CListCtrl*)GetDlgItem(IDC_VARIANTENLISTE);
	POSITION pos = mylist->GetFirstSelectedItemPosition();
	if (pos != NULL) {
		int index    = mylist->GetNextSelectedItem(pos);
		if (index >= 1) {
			CSubItem *osi = (CSubItem*) mylist->GetItemData(index);
			CSubItem *csi = new CSubItem(&m_pdoc->mysubcatalogs);

			if (osi->GetNext())	osi->GetNext()->SetPrev(csi);
			csi->SetNext(osi->GetNext());
			osi->SetNext(csi);
			csi->SetPrev(osi);
			
			csi->setDescription(osi->GetDescription());
			csi->SetPrice(osi->GetPrice());
			csi->setIdNr(osi->GetIdNr());

			//benutzerdef. felder
			POSITION p = CItem::extra_attrib_name.GetHeadPosition();
			while (p) {
				CCatAttribName *np = CItem::extra_attrib_name.GetAt(p);
				if ((np->use_in_subitems) && (np->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) 
				{
					csi->SetDatabyName(np->name, osi->GetDatabyName(np->name));
				}
				CItem::extra_attrib_name.GetNext(p);
			}

			POSITION pos;
			pos = m_pdoc->mysubitems.Find(osi);
			m_pdoc->mysubitems.InsertAfter(pos,csi);

			insertSubItem(csi,index+1);

			mylist->SetItemState(index,LVIS_SELECTED,LVIS_SELECTED);
			m_pdoc->SetModifiedFlag(TRUE);
			SetModified();
		}
	}
}


BOOL CItemPage4::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();

	if (m_ps->GetItem())
		EnableDialog(!m_ps->GetItem()->GetLink());
	else 
		EnableDialog(FALSE);

	return status;
}

/////////////////////////////////////////////////////////////////////////////
//	Ctrls in der Breite anpassen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		width			Breite des Fensters!
/////////////////////////////////////////////////////////////////////////////
void CItemPage4::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_VARIANTENLISTE);
	ASSERT(d1);

	int offsetListX = 30;
	int offsetListY = 30;
	
	int offsetBtnsY = 5;
	
	CRect pr;
	d1->GetWindowRect(pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - offsetListX, pr.top + height - offsetListY);
	d1->MoveWindow(&pr);

	// Btn-IDs
	int ids[4] = { IDC_LOESCHEN, IDC_UP, IDC_AB, IDC_KOPIEREN };
	for (int i = 0; i < 4; i++) {
		d1 = GetDlgItem(ids[i]);
		d1->GetWindowRect(pr);
		ScreenToClient(&pr);
		pr = CRect(pr.left, height - offsetBtnsY - pr.Height(), pr.left + pr.Width(), height - offsetBtnsY);
		d1->MoveWindow(&pr);
	}
}

BOOL CItemPage4::Save()
{
	if (!m_ps->GetItem()) return true;

	SetModified(false);
	CSubItem* si = m_ps->GetItem()->GetSubItem();
	while (si) {
		CSubItem* pi = m_ps->GetItem()->GetSubItem();
		while (pi) {
			if (((CString)si->GetIdNr() == (CString)pi->GetIdNr()) && (si != pi)) {
				AfxMessageBox("Achtung: Artikelnummer " + (CString) si->GetIdNr() + " ist mehrfach vorhanden");
				return false;
			}
			pi= pi->GetNext();
		}
		si= si->GetNext();
	}
	return true;
}

BOOL CItemPage4::OnKillActive() 
{
	Save();	
	return CPropertyPage::OnKillActive();
}
