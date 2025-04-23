// VisualFormsLib.cpp: Implementierung der Klasse CVisualFormsLib.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "VFLib.h"
#include "../catobj.h"
#include "VFSeite.h"
#include "VFLine.h"
#include "../VFLists.h"
#include "../mylists.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CVFLib::CVFLib()
{

}

CVFLib::~CVFLib()
{

}

// CPage über PageNr suchen
CPage* CVFLib::FindPageByPageNr(CString PageNumber,
										 CPageList *Pages)
{
	CPage* res = NULL;
	POSITION pos = Pages->GetHeadPosition();
	while (pos != NULL) {
		res = Pages->GetAt(pos);
		if (res->GetIdNr() == PageNumber) return res;
		Pages->GetNext(pos);
	}
	return NULL;
}

// CSeite über PageNr suchen
CVFSeite* CVFLib::FindSeiteByPageNr(CString PageNumber,
										   CVFSeiteList *Seiten)
{
	CVFSeite* pSeite = NULL;
	POSITION pos = Seiten->GetHeadPosition();
	while (pos != NULL) {
		pSeite = Seiten->GetAt(pos);
		if (pSeite->m_Seitennummer == PageNumber) return pSeite;
		Seiten->GetNext(pos);
	}
	return NULL;
}

// CVFLine über Anfangs-, Endseitennummer und Typ(pos / neg) suchen
CVFLine* CVFLib::FindLineBySeitenStr(CString seitennr_a, 
											  CString seitennr_b,
											  int PosNeg,
											  CVFLineList *Lines)
{
	POSITION pos;
	CVFLine* pline;
	pos = Lines->GetHeadPosition();
	if (seitennr_a == "0" || seitennr_b == "0") return NULL;
	while (pos != NULL) {
		pline = Lines->GetAt(pos);
		if (pline->GetPrevPage() == seitennr_a &&
			pline->GetNextPage() == seitennr_b && 
			pline->m_PosNeg == PosNeg) return pline;
		Lines->GetNext(pos);
	}
	return NULL;
}

CFormObj* CVFLib::FindFormBySeitenStr(CString seitennr_a, 
											  int PosNeg,
											  CFormObjList *forms)
{
	POSITION pos;
	CFormObj* form;
	pos = forms->GetHeadPosition();
	if (seitennr_a == "0") return NULL;
	while (pos != NULL) {
		form = forms->GetAt(pos);
		if (form->GetPageRef() == seitennr_a &&
			form->rtype == PosNeg) return form;
		forms->GetNext(pos);
	}
	return NULL;
}

// Anzahl der pos / neg Referenzen einer Seite zählen
int CVFLib::PageRefCount(CString seitennr, int type,
					     		  CVFLineList *Lines) {
	POSITION pos = Lines->GetHeadPosition();
	CFormObj* pf;
	int erg = 0;
	while (pos != NULL) {
		pf = Lines->GetAt(pos)->GetFormObj();
		if (seitennr == pf->GetPageRef()) {
			if (type == TYPE_ALL) {
				erg++;	
			} else if (type == TYPE_POS) {
				if (pf->rtype == CFormObj::CResultState::CR_POSITIVE) erg++;
			} else if (type == TYPE_NEG) {
				if (pf->rtype == CFormObj::CResultState::CR_NEGATIVE) erg++;
			}
		}
		Lines->GetNext(pos);
	}
	return erg;
}

void CVFLib::CopyList(CObList *pZiel, CObList *pQuelle)
{
	POSITION pos;
	CObject* pobj;
	if (pZiel == NULL || pQuelle == NULL) return;
	pos = pQuelle->GetHeadPosition();
	while (pos != NULL) {
		pobj = pQuelle->GetAt(pos);
		pZiel->AddTail(pobj);
		pQuelle->GetNext(pos);
	}
}
// Grössten x und y - Wert aller Seiten und Linien berechnen
CVFLib::TVFMaxXYRes CVFLib::GetMaxSize(CVFLineList *pLines, CVFSeiteList *pSeiten) {
	POSITION pos, posl;
	CPoint p;
	CVFSeite *ps;
	CVFLine *pl;
	CVFLib::TVFMaxXYRes res;

	res.x = 0;
	res.y = 0;

	pos = pLines->GetHeadPosition();
	while (pos != NULL) {
		pl = pLines->GetAt(pos);
		posl = pl->m_pPoints->GetHeadPosition();
		while (posl != NULL) {
			p = *(CPoint*)pl->m_pPoints->GetAt(posl);
			if (p.x > res.x) res.x = p.x;
			if (p.y > res.y) res.y = p.y;
			pl->m_pPoints->GetNext(posl);
		}
		pLines->GetNext(pos);
	}

	pos = pSeiten->GetHeadPosition();
	while (pos != NULL) {
		ps = pSeiten->GetAt(pos);
		p = ps->GetMiddlePoint() + CSize(ps->m_Durchmesser.x/2, ps->m_Durchmesser.y/2);
		if (p.x > res.x) res.x = p.x;
		if (p.y > res.y) res.y = p.y;
		pSeiten->GetNext(pos);
	}

	return res;
}

// CFormObj über IntIdNr suchen
CFormObj* CVFLib::FindFormByIdNr(int Id, CFormObjList *forms)
{
	POSITION pos = forms->GetHeadPosition();
	CFormObj* pf;
	while (pos != NULL) {
		pf = forms->GetAt(pos);
		if (pf->GetIntIdNr() == Id) return pf;
		forms->GetNext(pos);
	}
	return NULL;
}

// Umrechnung eines Punktes in andere Auflösungen (zum drucken)
CPoint CVFLib::ConvToPrint(CPoint p, int logpixelsx, int logpixelsy, int last) {
	p.x = MulDiv(p.x, logpixelsx, last);
	p.y = MulDiv(p.y, logpixelsy, last);
	return p;
}
