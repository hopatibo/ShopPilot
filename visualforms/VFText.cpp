// VFText.cpp: Implementierung der Klasse CVFText.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "VFText.h"
//#include "../catobj.h"
#include "../shop.h"
#include "VFLib.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL( CVFText, CObject , VERSIONABLE_SCHEMA | SCHEMA)
CVFText::CVFText()
{
	m_Diff = CSize(0,0);
}

CVFText::~CVFText()
{

}

CRect CVFText::GetRect()
{
	return m_Rect;
}

void CVFText::SetText(CString text)
{
	m_Text = text;
}

CString CVFText::GetText()
{
	return m_Text;
}

void CVFText::SetRect(CRect rect) {
	m_Rect = rect;
}

void CVFText::Serialize(CArchive& ar) {
	if (ar.IsStoring()) {
		ar << m_Text;
		ar << m_Rect;
	} else {
		ar >> m_Text;
		ar >> m_Rect;
	}
}

void CVFText::Zeichne(CDC *pDC, CDC *pViewDC, BOOL ausg, int _den_) {
	if (ausg == TRUE) {				// Ausgabe: Drucker
		LOGFONT lf;
		int fontheight = 8;
		memset(&lf,0,sizeof LOGFONT);

		lf.lfHeight = -MulDiv(fontheight, pDC->GetDeviceCaps(LOGPIXELSY), _den_);
		lf.lfWeight = FW_NORMAL;	   
		strcpy_s(lf.lfFaceName,"Courier New");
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

		pDC->SetMapMode(MM_TEXT); // Sets the mapping mode
		
		pDC->SelectObject(&bodyFont);

		CPoint text_lo,
			  text_ru;
		CPoint bild_mittelpunkt;

		int lx = pDC->GetDeviceCaps(LOGPIXELSX),
			ly = pDC->GetDeviceCaps(LOGPIXELSY);

		text_lo = CVFLib::ConvToPrint(m_Rect.TopLeft() + CSize(2, 2), lx, ly, _den_);
		text_ru = CVFLib::ConvToPrint(m_Rect.BottomRight() - CSize(2,2), lx, ly, _den_);
		CRect textrect = CRect(text_lo, text_ru);

		pDC->SelectObject(&bodyFont);
		// Textausgabe
		pDC->DrawText(m_Text, textrect, DT_LEFT | DT_WORDBREAK);
	} else {
		COLORREF cr = pDC->GetBkColor();
		if (m_IsSelected) {
			CPoint lo, lu, ro, ru;
			lo = CPoint(m_Rect.left, m_Rect.top);
			lu = CPoint(m_Rect.left, m_Rect.bottom);
			ro = CPoint(m_Rect.right, m_Rect.top);
			ru = CPoint(m_Rect.right, m_Rect.bottom);
			
			// Rechteck ausgaben
			pDC->Rectangle(m_Rect);
			
			// Resize-Rechteck ausgeben
			pDC->FillSolidRect(CRect(ru - CSize(3,3), ru + CSize(3,3)),
				RGB(0,0,0));
		}
		pDC->SetBkColor(cr);
		CRect prect = CRect(m_Rect.TopLeft() + CSize(2, 2),
							m_Rect.BottomRight() - CSize(2, 2));
		// Textausgabe
		pDC->DrawText(m_Text, prect, DT_WORDBREAK);
	}
}

BOOL CVFText::ClickedOnElement(CPoint p)
{
	if (m_Rect.PtInRect(p)) {
		CPoint diff;
		diff = CPoint(p.x - m_Rect.TopLeft().x, p.y - m_Rect.TopLeft().y);
		m_Diff = diff;
		return TRUE;
	}
	m_Diff = CSize(0,0);
	return FALSE;
}

void CVFText::MoveTo(CPoint p)
{
	CPoint lo, ru;
	lo = CPoint(p - m_Diff);
	ru = CPoint(m_Rect.Width() + lo.x, m_Rect.Height() + lo.y);
	m_Rect = CRect(lo, ru); 
}

BOOL CVFText::ClickedOnElementToResize(CPoint p)
{
	CPoint ru;
	ru = CPoint(m_Rect.right, m_Rect.bottom);
	CPoint lo = ru - CSize(3,3);
	ru += CSize(3,3);
	CRect rect = CRect(lo, ru);
	if (rect.PtInRect(p)) {
		return TRUE;
	}
	return FALSE;	
}

void CVFText::SetRightBottom(CPoint p)
{
	m_Rect = CRect(m_Rect.TopLeft(), p);
}
