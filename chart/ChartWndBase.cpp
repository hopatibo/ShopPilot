/************************************************************************************************
// $Header: /Surveyor/GuiLib/ChartWndBase.cpp 4     10/22/02 2:01p Scott.pelger $
//***********************************************************************************************
/************************************************************************************************/
/*                                                                                              */
/* File    : ChartWndBase.cpp                                                                   */
/*                                                                                              */
/* Purpose : base class for the four main windows contained within the CChartCtrl               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 10JUN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          10JUN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
#include "stdafx.h"
#include "ChartWndBase.h"

using namespace nsChart;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CChartWndBase

CChartWndBase::CChartWndBase() :
    m_pFont(NULL),
    m_crTextColor(RGB(0, 0, 0)),
    m_crWindowColor(RGB(0, 0, 0)),
    m_rcClientRect(0, 0, 0, 0),
    m_pMemDC(NULL),
    m_pPrintDC(NULL) {}

CChartWndBase::~CChartWndBase() {
    
    if (m_pFont)
        delete m_pFont;

    return;
    }

BEGIN_MESSAGE_MAP(CChartWndBase, CWnd)
	//{{AFX_MSG_MAP(CChartWndBase)
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChartWndBase message handlers

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartWndBase::SetFont()                                                           */
/*                                                                                              */
/* Purpose : sets the font for this window                                                      */
/*                                                                                              */
/* Inputs  : BYTE byPointSize -> size of the font                                               */
/*           char* psFontName -> name of the font                                               */
/*           BYTE byStyle -> styles to be applied to the font                                   */
/*                                                                                              */
/* Outputs : BOOL <- FALSE if sucessful, TRUE otherwise                                         */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 15MAY02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          15MAY02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
BOOL CChartWndBase::SetFont(BYTE byPointSize, char* psFontName, BYTE byStyle/*=0*/) {

    if (m_pFont)
        m_pFont->DeleteObject();
    
    if (!m_pFont) {
        m_pFont = new CFont;
        if (!m_pFont)
            return TRUE;
        }
    
    LOGFONT lf;
    
    memset(&lf, 0, sizeof(LOGFONT));
        
    strcpy_s(lf.lfFaceName, psFontName);

    lf.lfHeight     = byPointSize*10;
    lf.lfWeight     = byStyle&eBOLD?FW_BOLD:FW_NORMAL;
    lf.lfItalic     = byStyle&eITALIC;
    lf.lfUnderline  = byStyle&eUNDERLINE;
    
    CClientDC dc(this);

    m_pFont->CreatePointFontIndirect(&lf, &dc);

    m_yFontPointSize = byPointSize;
    m_FontName = psFontName;
    m_yFontStyle = byStyle;

    return FALSE;
    }

void CChartWndBase::OnLButtonDown(UINT nFlags, CPoint point) {
		
	CWnd::OnLButtonDown(nFlags, point);
    
    CWnd* pWnd = GetParent();
    if (pWnd) {
        //convert the point coordinate to that of the parents
        ClientToScreen(&point);
        pWnd->ScreenToClient(&point);
        LPARAM lParam(point.y<<16);
        lParam += point.x;
        pWnd->SendMessage(WM_LBUTTONDOWN, (WPARAM)nFlags, lParam);
        }

    return;
    }

void CChartWndBase::OnLButtonDblClk(UINT nFlags, CPoint point) {
		
	CWnd::OnLButtonDblClk(nFlags, point);

    CWnd* pWnd = GetParent();
    if (pWnd) {
        //convert the point coordinate to that of the parents
        ClientToScreen(&point);
        pWnd->ScreenToClient(&point);
        LPARAM lParam(point.y<<16);
        lParam += point.x;
        pWnd->SendMessage(WM_LBUTTONDBLCLK, (WPARAM)nFlags, lParam);
        }

    return;
    }

void CChartWndBase::OnRButtonDown(UINT nFlags, CPoint point) {
		
	CWnd::OnRButtonDown(nFlags, point);
    
    CWnd* pWnd = GetParent();
    if (pWnd) {
        //convert the point coordinate to that of the parents
        ClientToScreen(&point);
        pWnd->ScreenToClient(&point);
        LPARAM lParam(point.y<<16);
        lParam += point.x;
        pWnd->SendMessage(WM_RBUTTONDOWN, (WPARAM)nFlags, lParam);
        }

    return;
    }

void CChartWndBase::OnMouseMove(UINT nFlags, CPoint point) {
		
	CWnd::OnMouseMove(nFlags, point);

    CWnd* pWnd = GetParent();
    if (pWnd) {
        //convert the point coordinate to that of the parents
        ClientToScreen(&point);
        pWnd->ScreenToClient(&point);
        LPARAM lParam(point.y<<16);
        lParam += point.x;
        pWnd->SendMessage(WM_MOUSEMOVE, (WPARAM)nFlags, lParam);
        }

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartWndBase::CalculateFontHeight()                                               */
/*                                                                                              */
/* Purpose : calculates the height of the current font                                          */
/*                                                                                              */
/* Inputs  : NONE                                                                               */
/*                                                                                              */
/* Outputs : int <- the height of the font                                                      */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 08OCT02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          08OCT02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
int CChartWndBase::CalculateFontHeight() {

    if (!m_pFont) {
        //ASSERT(FALSE);
        return 0;
        }

    CClientDC DC(this);

    return DC.GetTextExtent("X", 1).cy;
    }

//***********************************************************************************************
// END OF FILE
// $Log: /Surveyor/GuiLib/ChartWndBase.cpp $
// 
// 4     10/22/02 2:01p Scott.pelger
// added OnMouseMove() and CalculateFontHeight(). also added three members
// that store the font point size, style, and name for retrieval
// 
// 3     9/27/02 4:07p Scott.pelger
// in process of adding printing functionality
// 
// 2     9/25/02 8:55a Scott.pelger
// updated chart code to provide image exportation as bmp file
// 
// 1     8/30/02 3:06p Scott.pelger
// initial version
//***********************************************************************************************

