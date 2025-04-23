// PagePreviewWnd.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "resource.h"
#include "PagePreviewWnd.h"
#include "PageSPage1.h"
#include "shop.h"



#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPagePreviewWnd

CPagePreviewWnd::CPagePreviewWnd()
{
}

CPagePreviewWnd::~CPagePreviewWnd()
{
}


BEGIN_MESSAGE_MAP(CPagePreviewWnd, CWnd)
	//{{AFX_MSG_MAP(CPagePreviewWnd)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPagePreviewWnd -Behandlungsroutinen

void CPagePreviewWnd::OnPaint() 
{

	LOGFONT m_logfont;
	CFont font,font2,font3;
	CPaintDC dc(this); // Gerätekontext für Zeichnen
	CRect rect;
	GetClientRect(rect);
	rect.DeflateRect(2,2);
	CBrush brushNew(RGB(128,128,128));
	dc.SetTextColor(RGB(0,0,255));

	memset(&m_logfont, 0, sizeof m_logfont);
	m_logfont.lfHeight = -10;
	lstrcpy(m_logfont.lfFaceName, _T("Arial"));
	m_logfont.lfOutPrecision = OUT_TT_PRECIS;
	m_logfont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
	m_logfont.lfQuality = PROOF_QUALITY;
	m_logfont.lfUnderline = TRUE;
	m_logfont.lfPitchAndFamily = FF_SWISS | VARIABLE_PITCH;
	font.CreateFontIndirect(&m_logfont);

	m_logfont.lfHeight = -9;
	font3.CreateFontIndirect(&m_logfont);
	m_logfont.lfUnderline = FALSE;
	font2.CreateFontIndirect(&m_logfont);


    CBrush* pBrushOld = dc.SelectObject(&brushNew);
	
	CFont* pFontOld = dc.SelectObject(&font);

	if (pg->m_lstandard == 0) dc.TextOut(0,40,hm->standard);
	if (pg->m_lstandard == 1) 
		if (pg->m_miticon) {
			rect.DeflateRect(18,18);dc.Ellipse(rect);
			CFont* pdummy = dc.SelectObject(&font3);
			dc.TextOut(0,55,"TextText");
		} else {
			dc.TextOut(0,40,"TextText");
		}
	if (pg->m_lstandard == 2) 	{rect.DeflateRect(12,12);dc.Ellipse(rect);}
	if (pg->m_lstandard == 3) 	{
		rect.DeflateRect(3,20);dc.Rectangle(rect);
		CFont* pdummy = dc.SelectObject(&font2);
		dc.SetBkColor(RGB(255,128,128));
		dc.TextOut(15,30,"TextText");}
	dc.SelectObject(pBrushOld);
	dc.SelectObject(pFontOld);


}

BOOL CPagePreviewWnd::OnEraseBkgnd(CDC* pDC) 
{
	// Gleiche Hintergrundfarbe wie die des Dialogfelds verwenden
	//  (Eigenschaftsblatt).

	CWnd* pParentWnd = GetParent();
	HBRUSH hBrush = (HBRUSH)pParentWnd->SendMessage(WM_CTLCOLORDLG,
		(WPARAM)pDC->m_hDC, (LPARAM)pParentWnd->m_hWnd);
	CRect rect;
	GetClientRect(rect);
	pDC->FillRect(&rect, CBrush::FromHandle(hBrush));
	return TRUE;
}
