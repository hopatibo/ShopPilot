/************************************************************************************************
// $Header: /Surveyor/GuiLib/ChartWnd.cpp 3     9/27/02 4:07p Scott.pelger $
//***********************************************************************************************
/************************************************************************************************/
/*                                                                                              */
/* File    : ChartWnd.cpp                                                                       */
/*                                                                                              */
/* Purpose : interface for the plot area of the CChartCtrl                                      */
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
#include "ChartWnd.h"
#include <time.h>
#include "MemDC.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

using namespace nsChart;

CChartWnd::CChartWnd() : 
    m_Axis(), 
    m_pYAxisFont(NULL), 
    m_bRotate(FALSE), 
    m_eStyle(SHOW_POPUP_WINDOWS_BR_IN),
    m_pCurrentDataPoint(NULL),
    m_bScrolling(FALSE),
    m_bRefreshDisplayCompletely(FALSE) {
	m_pCallbackFunc = NULL;
}

CChartWnd::~CChartWnd() {
    
    if (m_pYAxisFont)
        delete m_pYAxisFont;

    return;
    }

BEGIN_MESSAGE_MAP(CChartWnd, CChartWndBase)
	//{{AFX_MSG_MAP(CChartWnd)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_LBUTTONDBLCLK()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartWnd::DrawChart()                                                             */
/*                                                                                              */
/* Purpose : carries out the grunt work of drawing the chart using a mem dc to prevent the      */
/*           control from flickering. after the control is completely drawn a copy is made to   */
/*           be used in OnPaint for fast updates.                                               */
/*                                                                                              */
/* Inputs  : NONE                                                                               */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 15MAY02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          15MAY02     initial version                                            */
/* Scott Pelger          24SEP02     modified CMemDCChart to handle the bitmap creation              */
/*                                                                                              */
/************************************************************************************************/
void CChartWnd::DrawChart() {

    CClientDC dc(this);
    
    /****set up the memory DC****/
    CBitmap     memBitmap;
    CRect       rcClient;
    GetClientRect(&rcClient);
    CMemDCChart      memDC(&dc, &rcClient, &memBitmap);
	
    m_rcClientRect = rcClient;
    /****set up the memory DC****/
    
    memDC.FillSolidRect(&m_rcClientRect, m_crWindowColor);
    dc.SelectObject(m_pFont);
    memDC.SetTextColor(m_crTextColor);
    
    m_rcClientRect.DeflateRect(5, 5);
    
    if (TYPE_BAR==m_DataSeriesArray.GetChartType()) {
        double dMin(0);
        double dMax(m_DataSeriesArray.GetMaxInAllSeries()+1);
        m_Axis.SetAxisScale(X_AXIS, dMin, dMax);
        m_Axis.SetScaleStep(X_AXIS, 1, 1);
        }
    
    m_Axis.DrawAxis(&memDC, &m_rcClientRect, m_pCallbackFunc, m_callbackOffset);
    
    //if the vertical scaling has changed we need to force
    //a complete redraw of the chart, if we are not scrolling
    //then we always do a full redraw
    if (m_Axis.HasVerticalScalingChanged())
        m_bRefreshDisplayCompletely = !(m_bScrolling = FALSE);
    
    m_DataSeriesArray.DrawData(&memDC, &m_Axis);
    m_DataSeriesArray.DrawIcons(&memDC, &m_Axis);
    
    /****restore the original DC****/
    dc.BitBlt(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
    
    if (m_DataSeriesArray.DataRemoved()&&TYPE_STRIP_CHART_FILLED==m_eChartType)
        m_bScrolling = TRUE;
    /****make a copy of the new plot area****/
    m_PlotRect = m_Axis.GetRect();
    m_GraphBitmap.DeleteObject();
    CMemDCChart memDC2(&memDC, &m_PlotRect, &m_GraphBitmap);
    memDC2.BitBlt(0, 0, m_PlotRect.Width(), m_PlotRect.Height(), &memDC, m_PlotRect.left, m_PlotRect.top, SRCCOPY);
    /****make a copy of the new plot area****/
    
    //next, let's make a copy of the entire chart window for fast OnPaint() updates
    GetClientRect(&rcClient);
    
    m_WholeBitmap.DeleteObject();
    m_WholeBitmap.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
    memDC2.SelectObject(&m_WholeBitmap);
    memDC2.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
    /****restore the original DC****/

    return;
    }

void CChartWnd::OnPaint() {
	
    if (m_pPrintDC)
        return;

    CRect rcClient;
    GetClientRect(&rcClient);
    
    CPaintDC dc(this);

    CMemDCChart memDC(&dc);
    memDC.SelectObject(&m_WholeBitmap);
    dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartWnd::Draw()                                                                  */
/*                                                                                              */
/* Purpose : draws to the passed in CMemDCChart                                                      */
/*                                                                                              */
/* Inputs  : CMemDCChart* pMemDC -> memdc to draw to                                                 */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 24SEP02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          24SEP02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartWnd::Draw(CMemDCChart* pMemDC) {

    GetClientRect(&m_rcClientRect);
    
    pMemDC->FillSolidRect(&m_rcClientRect, m_crWindowColor);
    pMemDC->SelectObject(m_pFont);
    pMemDC->SetTextColor(m_crTextColor);
    
    m_rcClientRect.DeflateRect(5, 5);
    
    if (TYPE_BAR==m_DataSeriesArray.GetChartType()) {
        double dMin(0);
        double dMax(m_DataSeriesArray.GetMaxInAllSeries()+1);
        m_Axis.SetAxisScale(X_AXIS, dMin, dMax);
        m_Axis.SetScaleStep(X_AXIS, 1, 1);
        }
    
    m_Axis.DrawAxis(pMemDC, &m_rcClientRect, m_pCallbackFunc, m_callbackOffset);
    
    m_bRefreshDisplayCompletely = TRUE;
    
    m_DataSeriesArray.DrawData(pMemDC, &m_Axis);
    m_DataSeriesArray.DrawIcons(pMemDC, &m_Axis);
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartWnd::SetFont()                                                               */
/*                                                                                              */
/* Purpose : carries out the grunt work of drawing the chart using a mem dc to prevent the      */
/*           control from flickering. after the control is completely drawn a copy is made to   */
/*           be used in OnPaint for fast updates.                                               */
/*                                                                                              */
/* Inputs  : BYTE byPointSize -> desired point size of font                                     */
/*           char* psFontName -> desired font name to use                                       */
/*           BYTE byStyle -> desired styles of font such as BOLD, ITALIC, and UNDERLINE         */
/*                                                                                              */
/* Outputs : BOOL <- TRUE if an error occured, FALSE otherwise                                  */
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
BOOL CChartWnd::SetFont(BYTE byPointSize, char* psFontName, BYTE byStyle/*=0*/) {

    CChartWndBase::SetFont(byPointSize, psFontName, byStyle);

    if (m_pYAxisFont)
        m_pYAxisFont->DeleteObject();
    
    if (!m_pYAxisFont) {
        m_pYAxisFont = new CFont;
        if (!m_pYAxisFont)
            return TRUE;
        }
    
    LOGFONT lf;
    
    memset(&lf, 0, sizeof(LOGFONT));
        
    strcpy_s(lf.lfFaceName, psFontName);

    lf.lfHeight     = byPointSize*10;
    lf.lfWeight     = byStyle&eBOLD?FW_BOLD:FW_NORMAL;
    lf.lfItalic     = byStyle&eITALIC;
    lf.lfUnderline  = byStyle&eUNDERLINE;
    lf.lfOrientation = 900;
    lf.lfEscapement  = 900;
  
    CClientDC dc(this);

    m_pYAxisFont->CreatePointFontIndirect(&lf, &dc);

    m_Axis.m_pYAxisFont = m_pYAxisFont;
    m_Axis.m_pFont = m_pFont;

    return FALSE;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartWnd::_DataPointHitTest()                                                     */
/*                                                                                              */
/* Purpose : cycles through all data points and determines if this point lies within it's       */
/*           detect region                                                                      */
/*                                                                                              */
/* Inputs  : CPoint& Point -> the point to test                                                 */
/*                                                                                              */
/* Outputs : CDataPoint* <- pointer to the data point if found                                  */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 12JUN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          12JUN02     initial version                                            */
/* Scott Pelger          27JUN02     return NULL if chart is any strip chart                    */
/* Scott Pelger          28JUN02     force nNumberOfSeries to 1 if chart is any pie chart,      */
/*                                   skip data series' that contain no data points              */
/* Scott Pelger          07AUG02     only check the detect region if it is valid                */
/*                                                                                              */
/************************************************************************************************/    
CDataPoint* CChartWnd::_DataPointHitTest(CPoint& Point) {

    if (TYPE_STRIP_CHART        ==m_DataSeriesArray.GetChartType()||
        TYPE_STRIP_CHART_FILLED ==m_DataSeriesArray.GetChartType())
        return NULL;

    int nNumberOfSeries(m_DataSeriesArray.GetCount());
    int nNumberInSeries(m_DataSeriesArray.GetMaxInAllSeries());

    CDataSeries* pDataSeries = NULL;
    CDataPoint* pDataPoint = NULL;
    
    if (TYPE_PIE        ==m_DataSeriesArray.GetChartType()||
        TYPE_ROTATED_PIE==m_DataSeriesArray.GetChartType())
        nNumberOfSeries = 1;

    for (int i(nNumberOfSeries-1);i>-1;i--) {
        if (!(pDataSeries = (CDataSeries*)m_DataSeriesArray.GetDataSeries(i)))
            continue;
        
        for (int j(nNumberInSeries-1);j>-1;j--) {
            //if no data points in this series skip on to the next
            if (!(pDataSeries->GetCount()))
                break;
            
            if (!(pDataPoint = pDataSeries->GetAt(j)))
                continue;

            if (TYPE_AREA==m_eChartType) {
                //for area chart we only have one data point to test for
                if (!(pDataPoint = pDataSeries->GetAt(0)))
                    continue;
                }
            
            if (pDataPoint->m_DetectRegion.m_hObject&&pDataPoint->m_DetectRegion.PtInRegion(Point))
                return pDataPoint;
            }
        }
    
    return NULL;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartWnd::_ExecuteDoubleClick()                                                   */
/*                                                                                              */
/* Purpose : sends a message and a data point to the parent if the point lies within the data   */
/*           point                                                                              */
/*                                                                                              */
/* Inputs  : CPoint& Point -> double click point                                                */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 12JUN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          12JUN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartWnd::_ExecuteDoubleClick(UINT nFlags, CPoint& Point) {

    CDataPoint* pDataPoint = _DataPointHitTest(Point);
    
    if (pDataPoint)
        GetParent()->SendMessage(WM_LBUTTONDBLCLK_DATA_POINT, (WPARAM)pDataPoint, NULL);
    else {
        CWnd* pWnd = GetParent();
        if (pWnd) {
            //convert the point coordinate to that of the parents
            ClientToScreen(&Point);
            pWnd->ScreenToClient(&Point);
            LPARAM lParam(Point.y<<16);
            lParam += Point.x;
            pWnd->SendMessage(WM_LBUTTONDBLCLK, (WPARAM)nFlags, lParam);
            }
        }
    
    return;
    }

void CChartWnd::OnLButtonDblClk(UINT nFlags, CPoint point) {
		
	_ExecuteDoubleClick(nFlags, point);
    
    return;
    }

void CChartWnd::OnLButtonDown(UINT nFlags, CPoint point) {
		
	CChartWndBase::OnLButtonDown(nFlags, point);

    if (TYPE_LINE==m_eChartType||TYPE_PIE==m_eChartType)
        return;

    if (MK_CONTROL&nFlags)
        m_bRotate = TRUE;
    
    return;
    }

void CChartWnd::OnLButtonUp(UINT nFlags, CPoint point) {
	
	CChartWndBase::OnLButtonUp(nFlags, point);
    
    m_bRotate = FALSE;
    
    return;
    }

void CChartWnd::OnMouseMove(UINT nFlags, CPoint point) {
	
	CChartWndBase::OnMouseMove(nFlags, point);
    
    if (TYPE_STRIP_CHART==m_eChartType||
        TYPE_STRIP_CHART_FILLED==m_eChartType)
        return;

    if (SHOW_POPUP_WINDOWS&m_eStyle&&!m_bRotate)
        _DisplayPopupWindow(point);
    else
        m_PopupWindow.ShowWindow(SW_HIDE);
    
    if (!(MK_CONTROL&nFlags)||!(MK_LBUTTON&nFlags))
        m_bRotate = FALSE;
    
    if (!m_bRotate)
        return;

    CRect Rect;
    GetClientRect(&Rect);
    double dHorSlope = 90./Rect.Width();
    double dVerSlope = 90./Rect.Height();
    
    if (TYPE_ROTATED_PIE==m_eChartType) {
        SetPieChartHeight(dHorSlope*point.x);
        SetPieChartElevation(dVerSlope*point.y);
        }
    else {
        SetHorzRotation(dHorSlope*point.x);
        SetVertRotation(dVerSlope*point.y);
        }

    GetParent()->SendMessage(CHART_UPDATE_WINDOW);

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartWnd::_DisplayPopupWindow()                                                   */
/*                                                                                              */
/* Purpose : shows/hides the popup window for a specific data item based on the location of     */
/*           the mouse pointer                                                                  */
/*                                                                                              */
/* Inputs  : CPoint& Point -> point of the mouse cursor                                         */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 15MAY02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          15MAY02     initial version                                            */
/* Scott Pelger          28JUN02     preventing the popup window from being clipped             */
/*                                                                                              */
/************************************************************************************************/
void CChartWnd::_DisplayPopupWindow(CPoint& Point) {
    
    CDataPoint* pDataPoint = _DataPointHitTest(Point);

    if (pDataPoint) {
        if (!m_PopupWindow.IsWindowVisible())
            m_PopupWindow.ShowWindow(SW_SHOW);
        if (m_pCurrentDataPoint!=pDataPoint) {
            CRect Rect;
            pDataPoint->m_PopupRegion.GetRgnBox(&Rect);

            CString WindowText("MessageTextHere");
            GetParent()->SendMessage(WM_GET_POPUP_TEXT, (WPARAM)pDataPoint, (LPARAM)&WindowText);
            m_PopupWindow.SetWindowText(WindowText);
            
            CRect WindowRect(0, 0, 0, 0);
            
            m_PopupWindow.GetWindowRect(WindowRect);
            if (!m_pCurrentDataPoint)
                m_PopupWindow.ShowWindow(SW_SHOW);

            int nX, nY;
            static int  nD(0);
            if (TYPE_PIE==m_eChartType||
                TYPE_ROTATED_PIE==m_eChartType) {
                //using WIN coordinates the m_PopupRegion point lies in a quadrant relative to the center
                //point of the bounding rect for the pie chart. x >= 0 if the point lies directly above/below
                //or to the right of the center point, y >= 0 if the point lies directly left/right or
                //below the center point
                CPoint Point = Rect.TopLeft();
                if (Rect.left>0)
                    nX = Rect.left - WindowRect.Width();
                else
                    nX = -Rect.left;
                if (Rect.top>0)
                    nY = Rect.top - WindowRect.Height();
                else
                    nY = -Rect.top;
                }
            else {
                switch (m_eStyle&0x11F) {
                    case SHOW_POPUP_WINDOWS_TL_IN :
                        nX = Rect.left;
                        nY = Rect.top;
                        break;
                    case SHOW_POPUP_WINDOWS_BL_IN :
                        nX = Rect.left;
                        nY = Rect.bottom-WindowRect.Height();
                        break;
                    case SHOW_POPUP_WINDOWS_BR_IN :
                        nX = Rect.right-WindowRect.Width();
                        nY = Rect.bottom-WindowRect.Height();
                        break;
                    case SHOW_POPUP_WINDOWS_TR_IN :
                        nX = Rect.right-WindowRect.Width();
                        nY = Rect.top;
                        break;
                    case SHOW_POPUP_WINDOWS_TL_OUT :
                        nX = Rect.left;
                        nY = Rect.top-WindowRect.Height();;
                        break;
                    case SHOW_POPUP_WINDOWS_BL_OUT :
                        nX = Rect.left;
                        nY = Rect.bottom;
                        break;
                    case SHOW_POPUP_WINDOWS_BR_OUT :
                        nX = Rect.right-WindowRect.Width();
                        nY = Rect.bottom;
                        break;
                    case SHOW_POPUP_WINDOWS_TR_OUT :
                        nX = Rect.right-WindowRect.Width();
                        nY = Rect.top-WindowRect.Height();
                        break;
                    default /*CENTERED*/ :
                        nX = Rect.CenterPoint().x-WindowRect.Width()/2;
                        nY = Rect.CenterPoint().y-WindowRect.Height()/2;
                    }
                }

			nY -= 10;

            //don't allow the popup window to be clipped off the screen
            GetClientRect(&Rect);
            if (Rect.left>nX)
                nX += 10+Rect.left-nX;
            if (Rect.top>nY)
                nY += 10+Rect.top-nY;

            if (Rect.right<nX+WindowRect.Width())
                nX -= 10+nX+WindowRect.Width()-Rect.right;
            if (Rect.right<nY+WindowRect.Height())
                nY -= 10+nY+WindowRect.Height()-Rect.bottom;

            m_PopupWindow.MoveWindow(nX, nY, WindowRect.Width(), WindowRect.Height());
            m_pCurrentDataPoint = pDataPoint;
            }
        }
    else {
        m_PopupWindow.ShowWindow(SW_HIDE);
        m_pCurrentDataPoint = NULL;
        }
    
    return;
    }

int CChartWnd::OnCreate(LPCREATESTRUCT lpCreateStruct) {
	
    if (CChartWndBase::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	m_PopupWindow.Create(NULL, NULL, WS_CHILD|WS_VISIBLE, CRect(0, 0, 0, 0), this, ID_CHART+10);
    m_PopupWindow.ShowWindow(SW_HIDE);
    m_PopupWindow.SetWindowColor(RGB(255, 255, 198));
    m_PopupWindow.SetFont(10, "Arial", 0);
    
	return 0;
    }

void CChartWnd::OnSize(UINT nType, int cx, int cy) {
	
    CChartWndBase::OnSize(nType, cx, cy);
	
    m_bScrolling = FALSE;
    
    if (m_rcClientRect==CRect(0, 0, 0, 0))
        return;
    
    DrawChart();
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartWnd::SetChartType()                                                          */
/*                                                                                              */
/* Purpose : sets the type of the chart                                                         */
/*                                                                                              */
/* Inputs  : enum CHART_TYPE eChartType -> chart type                                           */
/*                                                                                              */
/* Outputs : NONE                                                                               */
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
void CChartWnd::SetChartType(enum CHART_TYPE eChartType) {
    
    m_eChartType = m_DataSeriesArray.SetChartType(eChartType);
    
    if (TYPE_STRIP_CHART_FILLED==m_eChartType)
        m_DataSeriesArray.PrepareStripChartForScrolling(&m_bScrolling, &m_bRefreshDisplayCompletely, &m_GraphBitmap);
    
    return;
    }

//***********************************************************************************************
// END OF FILE
// $Log: /Surveyor/GuiLib/ChartWnd.cpp $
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
