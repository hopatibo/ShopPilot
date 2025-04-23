// PropertyPageExt.cpp: Implementierung der Klasse CPropertyPageExt.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "PropertyPageExt.h"

#include "Itemsheet.h"
#include "istooldoc.h"
#include "artikeloptionenview.h"
#include "istoolrightview.h"
#include "istoolrvkunden.h"
#include "kundensheet.h"
#include "mainfrm.h"
#include "ordersheet.h"
#include "istoolrvorder.h"
#include "istoolrvsubkat.h"
#include "itemexsheet.h"

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CPropertyPageExt::CPropertyPageExt(UINT idd):CPropertyPage(idd)
{
	m_iEnabled = CPropertyPageExt::enable::EnableAll;
	SetModified(FALSE);
}

CPropertyPageExt::~CPropertyPageExt()
{

}

//void CPropertyPageExt::ResizeCtrls(int width,int height) {}


void CPropertyPageExt::EnableDialog(BOOL show) {}

BOOL CPropertyPageExt::PreTranslateMessage(MSG* pMsg)
{	
	if (pMsg->message == WM_KEYDOWN) {
		SHORT s = ::GetAsyncKeyState(VK_CONTROL);
		if (s != 0) {
			int state = 0; // Prev: -1 | Next: 1 | Weder noch: 0
			
			switch (pMsg->wParam) {
			case VK_UP: state = -1; break;
			case VK_DOWN: state = 1; break;
			default: state = 0; break;
			}

			CWnd* ps = GetParent();
			if (!ps) return 0;

			if (ps->IsKindOf(RUNTIME_CLASS(CItemSheet)) && state) {
				if (state == 1)		((CItemSheet*)ps)->m_pdoc->m_pRightView->m_pArtikelView->OnNext();				
				if (state == -1)	((CItemSheet*)ps)->m_pdoc->m_pRightView->m_pArtikelView->OnPrev();
			} else if (ps->IsKindOf(RUNTIME_CLASS(CKundenSheet)) && state) {
				if (state == 1)		((CIstoolRVKunden*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWKUNDEN))->OnNext();
				if (state == -1)	((CIstoolRVKunden*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWKUNDEN))->OnPrev();
			} else if (ps->IsKindOf(RUNTIME_CLASS(COrderSheet)) && state) {
				if (state == 1)		((CIstoolRVOrder*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWORDER))->OnNext();
				if (state == -1)	((CIstoolRVOrder*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWORDER))->OnPrev();
			} else if (ps->IsKindOf(RUNTIME_CLASS(CItemExSheet)) && state) {
				if (state == 1)		((CIstoolRVSubkat*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWSUBKAT))->OnNext();
				if (state == -1)	((CIstoolRVSubkat*)pMFRAME->GetView(MF_VIEW_RIGHTVIEWSUBKAT))->OnPrev();
			}  

			// Nötig, damit andere Tastenkombinationen mit CTRL oder AltGr funktionieren
			if (!state) return CPropertyPage::PreTranslateMessage(pMsg);
			else return 1;
		}
	}	

	return CPropertyPage::PreTranslateMessage(pMsg);
}




//////////////////////////////////////////////////////////////////////////////////////////
// Hilfsklasse für benutzerdefinierte Felder
//////////////////////////////////////////////////////////////////////////////////////////
#include "catattrib.h"
#include ".\propertypageext.h"
#include "mylists.h"
CNVBuffer::CNVBuffer() {
	next=NULL;
}

// Return TRUE if identical 
BOOL CNVBuffer::AreListsEuqal(CCatAttribList *adl, CNVBuffer *siebuf) {
	POSITION pos = adl->GetHeadPosition();
	while(pos && siebuf) { // für alle Data Einträge
		CCatAttribData * ad = adl->GetAt(pos);
		if (siebuf->value != ad->GetValue())
			return FALSE;
		siebuf = siebuf->next;	
		adl->GetNext(pos);
	}
	return TRUE;
}

void CNVBuffer::DeleteBuffer(CNVBuffer **p) {
	if (*p) {
		CNVBuffer *pn = (*p)->next;
		while(*p) {
			delete (*p);
			(*p) = pn;
			if (*p) pn = (*p)->next;
		}
	}
	*p = NULL;
}

void CNVBuffer::AddBuffer(CNVBuffer **buffer, CString value, CCatAttribData* ad) {

	CNVBuffer *np = new CNVBuffer; 
	CNVBuffer *p  = *buffer; 

	// vorbelegen
	np->next = NULL;
	np->ad = ad;
	np->value = value;
	
	if(p) { //Ende finden
		while(p->next) {
			p = p->next;
		}
		p->next = np;
	} // erster Eintrag
	else
		*buffer = np;
}


//////////////////////////////////////////////////////////////////////////////////////////
// Hilfsklasse für Page3  (Varianten in Subkatalog)
//////////////////////////////////////////////////////////////////////////////////////////

CSubItemExBuf::CSubItemExBuf() {
	// vorbelegen
	next = NULL;

}

void CSubItemExBuf::CreateCopiedList(CSubItem *si, CSubItemExBuf **buffer) {

	CSubItemExBuf* np;
	CSubItemExBuf* p;
	DeleteBuffer(buffer);

	while(si) { 
		np = new CSubItemExBuf;
		if (*buffer) {
			p->next = np;
			p = np;
		} else { // erstes Element
			(*buffer) = np;
			p = np;
		}
		p->Price = si->subitemexroot->GetPrice();
		p->Description = si->subitemexroot->GetDescription();
		p->si = si;
		si = si->GetNext();
	}
}

// Return TRUE if identical 
BOOL CSubItemExBuf::AreListsEuqal(CSubItem *si, CSubItemExBuf *siebuf) {
	int countsi = 0;
	int countsibuf = 0;
	BOOL equal = TRUE;
	if (!siebuf && si) return FALSE;
	while (siebuf) {
		if(siebuf->si->subitemexroot->GetPrice() != siebuf->Price) {
			return FALSE;
		}
		if(siebuf->si->subitemexroot->GetDescription() != siebuf->Description) {
			return FALSE;
		}
		if (si) {
			si = si->GetNext();
			++countsi;
		}
		++countsibuf;
		siebuf = siebuf->next;
	}
	if (countsi - countsibuf) return FALSE;
	return TRUE;
}

void CSubItemExBuf::DeleteBuffer(CSubItemExBuf **p) {
	if (*p) {
		CSubItemExBuf *pn = (*p)->next;
		while(*p) {
			delete (*p);
			(*p) = pn;
			if (*p) pn = (*p)->next;
		}
	}
	*p = NULL;
}

void CSubItemExBuf::AddBuffer(CSubItemExBuf **buffer, CString price, CString descr, CSubItem *si) {

	CSubItemExBuf *np = new CSubItemExBuf; 
	CSubItemExBuf *p  = *buffer; 

	// vorbelegen
	np->next = NULL;
	np->si = si;
	np->Price = price;
	np->Description = descr;
	
	if(p) { //Ende finden
		CSubItemExBuf *pn = p->next;
		while(pn) {
			p = pn;
			pn = p->next;
		}
		p->next = np;
	} // erster Eintrag
	else
		*buffer = np;
}

CComboBoxExt::CComboBoxExt()
{
}

CComboBoxExt::~CComboBoxExt()
{

}

BOOL CComboBoxExt::PreTranslateMessage(MSG* pMsg)
{
	short s = ::GetAsyncKeyState(VK_CONTROL);

	if (s != 0) {
		return GetParent()->PreTranslateMessage(pMsg);
	}
	
	return CComboBox::PreTranslateMessage(pMsg);
}

BOOL CPropertyPageExt::IsModified(void)
{
	return m_bModified;
}

void CPropertyPageExt::SetModified(BOOL bModified)
{	
	m_bModified = bModified;
}

BOOL CPropertyPageExt::OnSetActive()
{
	((CPropertySheetExt*)GetParent())->Resize(this);

	return CPropertyPage::OnSetActive();
}
