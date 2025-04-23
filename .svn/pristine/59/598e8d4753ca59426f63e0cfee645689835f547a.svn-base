// Seite.cpp: Implementierung der Klasse CVFSeite.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "VFSeite.h"
#include "../catobj.h"
#include "../shop.h"
#include "VFLib.h"


#ifndef _SEITE_BILDER_GELADEN_
#include "../resource.h"
#define _SEITE_BILDER_GELADEN_
#endif

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////
//IMPLEMENT_DYNAMIC(CVFSeite, CGraphikObj)
IMPLEMENT_SERIAL( CVFSeite, CVFGraphikObj , VERSIONABLE_SCHEMA | SCHEMA)
CVFSeite::CVFSeite(int typ)
{
	m_Durchmesser = CPoint(100, 50);
	m_Rgn = NULL;
	if (typ == CPage::PT_FORM) m_Beschriftung = "Formular";
	else if (typ == CPage::PT_INFO) m_Beschriftung = "Info-Seite";
	m_BildFormular.LoadBitmap(IDB_BITMAPFORMULAR);
	m_BildInfo.LoadBitmap(IDB_BITMAPINFORMATION);
	m_Punkt1 = CPoint(0,0);
	m_IsSelected = FALSE;
}

CVFSeite::~CVFSeite()
{

}

void CVFSeite::Zeichne(CDC *pDC, CDC *pViewDC, BOOL ausg, int _den_)//, CClientDC* dc)
{
	if (ausg == TRUE) {			// Ausgabe: Drucker
		LOGFONT lf;
		int fontheight = 8;
		memset(&lf,0,sizeof LOGFONT);

		lf.lfHeight = -MulDiv(fontheight, pDC->GetDeviceCaps(LOGPIXELSY), _den_);
		lf.lfWeight = FW_NORMAL;	   
		strcpy(lf.lfFaceName,"Courier New");
		CFont bodyFont;
		bodyFont.CreateFontIndirect(&lf);

		double PixelProMm_H =  pDC->GetDeviceCaps(LOGPIXELSX) / (25.4);
		double PixelProMm_V =  pDC->GetDeviceCaps(LOGPIXELSY) / (25.4);
		double SeiteMm_H =     pDC->GetDeviceCaps(HORZSIZE) / (25.4);
		double SeiteMm_V =     pDC->GetDeviceCaps(VERTSIZE) / (25.4);

		int LinkerRand = (int) (10.0 * PixelProMm_H);
		int RechterRand = LinkerRand;
		int ObererRand = (int) (10.0 * PixelProMm_V);
		int UntererRand = ObererRand;

		pDC->SetMapMode(MM_TEXT);
		pDC->SelectObject(&bodyFont);
		if (m_Punkt1.x == 0 && m_Punkt1.y == 0) return;
		int typ = m_pPage->GetType();
		m_Seitennummer = m_pPage->GetIdNr();

		CSize bild_lo,
			  bild_ru;
		CPoint bild_mittelpunkt;

		int lx = pDC->GetDeviceCaps(LOGPIXELSX),
			ly = pDC->GetDeviceCaps(LOGPIXELSY);

		bild_lo = CVFLib::ConvToPrint(CPoint(60,35), lx, ly, _den_);
		bild_ru = CVFLib::ConvToPrint(CPoint(120,70), lx, ly, _den_);

		bild_mittelpunkt = CVFLib::ConvToPrint(GetMiddlePoint(), lx, ly, _den_);

		// Rechteck ausgeben
		pDC->FillSolidRect(CRect(bild_mittelpunkt-bild_lo, bild_ru), RGB(255,255,255));
		pDC->Rectangle(CRect(bild_mittelpunkt-bild_lo, bild_ru));

		// Beschriftungen ausgeben
		CRect rtext1;
		CPoint lo, ru;
		
		CSize diff_lo = CVFLib::ConvToPrint(CPoint(30,7), lx, ly, _den_);
		CSize diff_ru = CVFLib::ConvToPrint(CPoint(60,35), lx, ly, _den_);
		lo = CVFLib::ConvToPrint(m_Rect.TopLeft(), lx, ly, _den_);
		lo += diff_lo;

		diff_ru = CVFLib::ConvToPrint(CPoint(m_Rect.Width() -15, 20), lx, ly, _den_);
		
		ru = lo + diff_ru;
		rtext1 = CRect(lo, ru);
		pDC->SelectObject(&bodyFont);	
		pDC->DrawText(m_Beschriftung, rtext1, DT_LEFT | DT_WORDBREAK);

		CSize diff_l = CVFLib::ConvToPrint(CPoint(10,25), lx, ly, _den_),
			  diff_r = CVFLib::ConvToPrint(CPoint(m_Rect.Width() - 10, 25), lx, ly, _den_);
		CPoint linie_l = CVFLib::ConvToPrint(m_Rect.TopLeft(), lx, ly, _den_) + diff_l,
			   linie_r = CVFLib::ConvToPrint(m_Rect.TopLeft(), lx, ly, _den_) + diff_r;
		pDC->MoveTo(linie_l);
		pDC->LineTo(linie_r);

		lo = CVFLib::ConvToPrint(m_Rect.TopLeft(), lx, ly, _den_) + 
			 CVFLib::ConvToPrint(CPoint(10,30), lx, ly, _den_);
		ru = lo + 
			 CVFLib::ConvToPrint(CPoint(m_Rect.Width()-15,20), lx, ly, _den_);
		rtext1 = CRect(lo, ru);
		CString tessst = this->GetPage()->GetDescription();
		pDC->SelectObject(&bodyFont);
		pDC->DrawText(tessst, rtext1, DT_LEFT);// | DT_WORDBREAK);
		if (m_UDC != "") {
			lo = CVFLib::ConvToPrint(m_Rect.TopLeft(), lx, ly, _den_) + 
				 CVFLib::ConvToPrint(CPoint(10,45), lx, ly, _den_);
			ru = lo + 
				 CVFLib::ConvToPrint(CPoint(m_Rect.Width() - 15, 20), lx, ly, _den_);
			rtext1 = CRect(lo, ru);
			pDC->DrawText(m_UDC, rtext1, DT_LEFT | DT_WORDBREAK);
		}
	} else {		// Ausgabe: Bildschirm
		CFont pFont;
		pFont.CreatePointFont(80, "CourierNew", NULL);
		
		pDC->SelectObject(&pFont);

		if (m_Punkt1.x == 0 && m_Punkt1.y == 0) return;
		
		int typ = m_pPage->GetType();
		m_Seitennummer = m_pPage->GetIdNr();

		if (typ == CPage::PT_FORM) {
			m_Beschriftung = "Formular";
			pDC->DrawState(GetMiddlePoint() - CSize(60, 35), CSize(120, 70), m_BildFormular, DST_BITMAP, NULL);
		} else if (typ == CPage::PT_INFO) {
			m_Beschriftung = "Info-Seite";
			pDC->DrawState(GetMiddlePoint() - CSize(60, 35), CSize(120, 70), m_BildInfo, DST_BITMAP, NULL);
		}
		
		CRect rtext1;
		CPoint lo, ru;
		lo = m_Rect.TopLeft() + CSize(30, 7);
		ru = lo + CSize(m_Rect.Width() - 15, 20);
		rtext1 = CRect(lo, ru);
		
		pDC->DrawText(m_Beschriftung, rtext1, DT_LEFT | DT_WORDBREAK);

		pDC->MoveTo(m_Rect.TopLeft() + CSize(10, 25));
		pDC->LineTo(m_Rect.TopLeft() + CSize(m_Rect.Width() - 10, 25));

		lo = m_Rect.TopLeft() + CSize(10, 30);
		ru = lo + CSize(m_Rect.Width() - 15, 20);
		rtext1 = CRect(lo, ru);
		CString tessst = this->GetPage()->GetDescription();
		
		pDC->DrawText(tessst, rtext1, DT_LEFT);// | DT_WORDBREAK);
		if (m_UDC != "") {
			lo = m_Rect.TopLeft() + CSize(10, 45);
			ru = lo + CSize(m_Rect.Width() - 15, 20);
			rtext1 = CRect(lo, ru);
			pDC->DrawText(m_UDC, rtext1, DT_LEFT | DT_WORDBREAK);
		}
		
		// Selektiert ? 
		if (m_IsSelected) {
			CPoint lo, lu, ro, ru;
			lo = CPoint(m_Rect.left, m_Rect.top) - CSize(5, 5);
			lu = CPoint(m_Rect.left, m_Rect.bottom) - CSize(5, -5);
			ro = CPoint(m_Rect.right, m_Rect.top) - CSize(-5, 5);
			ru = CPoint(m_Rect.right, m_Rect.bottom) - CSize(-5, -5);

			pDC->MoveTo(lo);
			pDC->LineTo(lo + CSize(20, 0));
			pDC->MoveTo(lo);
			pDC->LineTo(lo + CSize(0, 20));

			pDC->MoveTo(lu);
			pDC->LineTo(lu + CSize(20, 0));
			pDC->MoveTo(lu);
			pDC->LineTo(lu + CSize(0, -20));

			pDC->MoveTo(ro);
			pDC->LineTo(ro + CSize(-20, 0));
			pDC->MoveTo(ro);
			pDC->LineTo(ro + CSize(0, 20));

			pDC->MoveTo(ru);
			pDC->LineTo(ru + CSize(-20, 0));
			pDC->MoveTo(ru);
			pDC->LineTo(ru + CSize(0, -20));

		}
	}
}

void CVFSeite::SetMiddlePoint(CPoint point)
{
	m_Punkt1 = point;
	SetRectCoords(point);
}

CRect CVFSeite::GetRectCoords()
{
	return m_Rect;
}

void CVFSeite::SetRectCoords(CPoint middlePoint)
{
	CRect rect;
	CPoint LinksOben, RechtsUnten;

	m_Punkt1 = middlePoint;

	LinksOben = GetMiddlePoint() - CSize(60, 35);
	RechtsUnten = GetMiddlePoint() + CSize(60, 35);
	rect = CRect(LinksOben, RechtsUnten);

	m_Rect = rect;
}

CPoint CVFSeite::GetMiddlePoint()
{
	return m_Punkt1;
}

BOOL CVFSeite::ClickedOnElement(CPoint *point)
{
	CRgn rgn;
	rgn.CreateRectRgnIndirect(m_Rect);
	if (rgn.PtInRegion(*point)) {
		*point = GetMiddlePoint();
		return TRUE;
	} else {
		return FALSE;
	}
}

void CVFSeite::SetPage(CPage *pPage)
{
	m_pPage = pPage;
	m_Seitennummer = m_pPage->GetIdNr();
}

CPage* CVFSeite::GetPage()
{
	return m_pPage;
}

CRgn* CVFSeite::GetRgn()
{
	if (m_Rgn != NULL) {
		delete m_Rgn;
	}
	m_Rgn = new CRgn;
	m_Rgn->CreateRectRgnIndirect(m_Rect);
	
	return m_Rgn;
}

void CVFSeite::Serialize(CArchive& ar) {
	if (ar.IsStoring() == TRUE) {
		ar << m_Beschriftung;
		ar << m_Rect;
		ar << m_Seitennummer;
		ar << m_Punkt1;
	} else {
		ar >> m_Beschriftung;
		ar >> m_Rect;
		ar >> m_Seitennummer;
		ar >> m_Punkt1;
	}
}

