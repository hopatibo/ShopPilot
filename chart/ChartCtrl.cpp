/************************************************************************************************
// $Header: /Surveyor/GuiLib/ChartCtrl.cpp 3     9/27/02 4:07p Scott.pelger $
//***********************************************************************************************
/************************************************************************************************/
/*                                                                                              */
/* File    : ChartCtrl.cpp                                                                      */
/*                                                                                              */
/* Purpose : interface for the CChartCtrl                                                       */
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
#include "ChartCtrl.h"
#include "math.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

using namespace nsChart;

extern double AutoScale(double dValue, BOOL bDirection);

CChartCtrl::CChartCtrl() : 
    m_bHeaderVisible(TRUE),
    m_bFooterVisible(TRUE),
    m_bLegendVisible(TRUE),
    m_pPrintDC(NULL),
	m_pCallbackFunc(NULL) {

    SetLegendPosition(eBOTTOM);
	//m_pCallbackFunc	= NULL;
    
    return;
    }

CChartCtrl::~CChartCtrl() {}

BEGIN_MESSAGE_MAP(CChartCtrl, CWnd)
	//{{AFX_MSG_MAP(CChartCtrl)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_RBUTTONDOWN()
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
    ON_MESSAGE(CHART_UPDATE_WINDOW, UpdateWindow)
    ON_MESSAGE(WM_GET_POPUP_TEXT, OnGetPopupText)
    ON_MESSAGE(WM_LBUTTONDBLCLK_DATA_POINT, OnDoubleClickDataPoint)
END_MESSAGE_MAP()

void CChartCtrl::Print() {

    CRect PageRect;
    if (_OnPreparePrinting(PageRect))
        return;

    _OnBeginPrinting(PageRect);

    _OnEndPrinting();

    return;
    }

int CChartCtrl::_OnPreparePrinting(CRect& PageRect) {

    CPrintDialog dlg(FALSE, PD_ALLPAGES|PD_HIDEPRINTTOFILE|PD_NOPAGENUMS|PD_RETURNDC|PD_USEDEVMODECOPIES);

    dlg.m_pd.Flags |= PD_NOSELECTION;
    
    switch(dlg.DoModal()) {
        case 0:
        case IDCANCEL:
            return TRUE;
        case IDOK:
            break;
        default:
            ASSERT(FALSE);
            return TRUE;
        }

    HDC hdc = dlg.CreatePrinterDC();

    if (!hdc)
        return TRUE;
   
    m_pPrintDC = new CMemDCChart;
    m_pPrintDC->Attach(hdc);
    
    DOCINFO info;
    memset(&info, 0, sizeof(info));
    
    /****Set the printer font****/
    //get the font size and name from the chart window
    //but first destroy the font
    m_PrintFont.DeleteObject();
    m_PrintFont.CreatePointFont(m_wndChartWnd.GetFontPointSize()*10, (LPCTSTR)m_wndChartWnd.GetFontName(), m_pPrintDC);
    m_pPrintDC->SelectObject(&m_PrintFont);
    /****Set the printer font****/

    if (-1==m_pPrintDC->StartDoc(&info))
        return TRUE;

    //initialize page characteristics
    int nPageVMargin = m_pPrintDC->GetDeviceCaps(LOGPIXELSY)/2;
    int nPageHMargin = m_pPrintDC->GetDeviceCaps(LOGPIXELSX)/2;
    int nPageHeight  = m_pPrintDC->GetDeviceCaps(VERTRES);
    int nPageWidth   = m_pPrintDC->GetDeviceCaps(HORZRES);
    
    PageRect.top = nPageVMargin;
    PageRect.left = nPageHMargin;
    
    PageRect.bottom = nPageHeight-nPageVMargin;
    PageRect.right = nPageWidth-nPageHMargin;
    
    return FALSE;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::_OnBeginPrinting()                                                     */
/*                                                                                              */
/* Purpose : starts the printing process by looping through all the column pages and for each   */
/*           page the rows                                                                      */
/*                                                                                              */
/* Inputs  : NONE                                                                               */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 11OCT01     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          11OCT01     initial version                                            */
/* Scott Pelger          27JAN03     lets only draw if the corresponding rect is not empty      */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::_OnBeginPrinting(CRect& PageRect) {

    //recalculate all chart component windows
    m_wndHeaderWnd.SetPrinting(m_pPrintDC);
    m_wndChartWnd.SetPrinting(m_pPrintDC);
    m_wndLegendWnd.SetPrinting(m_pPrintDC);
    m_wndFooterWnd.SetPrinting(m_pPrintDC);
    
    _RecalculateAllWindows(&PageRect);
    
    //print the chart
    if (!m_HeaderRect.IsRectEmpty()) {
        m_pPrintDC->m_Offset = m_HeaderRect.TopLeft();
        m_wndHeaderWnd.Draw(m_pPrintDC);
        }
    
    if (!m_ChartRect.IsRectEmpty()) {
        m_pPrintDC->m_Offset = m_ChartRect.TopLeft();
        m_wndChartWnd.Draw(m_pPrintDC);
        }
    
    if (!m_LegendRect.IsRectEmpty()) {
        m_pPrintDC->m_Offset = m_LegendRect.TopLeft();
        m_wndLegendWnd.Draw(m_pPrintDC);
        }
    
    if (!m_FooterRect.IsRectEmpty()) {
        m_pPrintDC->m_Offset = m_FooterRect.TopLeft();
        m_wndFooterWnd.Draw(m_pPrintDC);
        }

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::_OnEndPrinting()                                                       */
/*                                                                                              */
/* Purpose : terminates the printing and frees printing resources                               */
/*                                                                                              */
/* Inputs  : NONE                                                                               */
/*                                                                                              */
/* Outputs : int <- >= 0 if successful, negative value otherwise. see CDC::EndPage() and        */
/*           CDC::EndDoc() for details                                                          */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 11OCT01     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          11OCT01     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
int CChartCtrl::_OnEndPrinting() {

    int nResult(m_pPrintDC->EndPage());

    if (0>nResult)
        TRACE("Failure to EndPage(), error = %d\n", nResult);

    nResult = m_pPrintDC->EndDoc();
    if (0>nResult)
        TRACE("Failure to EndDoc(), error = %d\n", nResult);

    ::DeleteDC(m_pPrintDC->Detach());

    delete m_pPrintDC;
    m_pPrintDC = NULL;
    
    //restore the original chart component windows
    m_wndHeaderWnd.SetPrinting(FALSE);
    m_wndChartWnd.SetPrinting(FALSE);
    m_wndLegendWnd.SetPrinting(FALSE);
    m_wndFooterWnd.SetPrinting(FALSE);
    _RecalculateAllWindows();

    return 0;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::SetChartType()                                                         */
/*                                                                                              */
/* Purpose : sets the type of chart to be displayed. some chart types have forced attributes    */
/*                                                                                              */
/* Inputs  : enum CHART_TYPE eChartType -> type of chart to set                                 */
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
void CChartCtrl::SetChartType(enum CHART_TYPE eChartType) {

    m_eChartType = TYPE_NONE;

    //we don't allow either of the strip chart base types
    if (TYPE_STRIP_CHART==eChartType)
        eChartType = TYPE_STRIP_CHART_15;
    else if (TYPE_STRIP_CHART_FILLED==eChartType)
        eChartType = TYPE_STRIP_CHART_15_FILLED;
    
    //if a rotatable chart then set the defaults
    if (TYPE_BAR            ==eChartType||
        TYPE_ROTATED_PIE    ==eChartType) {
        SetDepth(50);
        SetHorzRotation(50);
        SetVertRotation(50);

        m_wndChartWnd.SetAxisStyles(X_AXIS, eAUTO_SCALE|eAXIS_BOTTOM|eTICK_MINOR|eTICK_MAJOR|eGRAT_MINOR|eGRAT_MAJOR);
        }
    else {
        SetDepth(0);
        SetHorzRotation(0);
        SetVertRotation(0);
        }

    //if a pie then don't draw the axis
    if (TYPE_PIE            ==eChartType||
        TYPE_ROTATED_PIE    ==eChartType)
        m_wndChartWnd.SetGenericAxisStyle(NO_DRAW);
    else
        m_wndChartWnd.SetGenericAxisStyle(DRAW);

    //set the generic axis style if a strip chart
    switch (eChartType) {
        case TYPE_STRIP_CHART_15:
        case TYPE_STRIP_CHART_30:
        case TYPE_STRIP_CHART_60:
        case TYPE_STRIP_CHART_120:
        case TYPE_STRIP_CHART_300:
        case TYPE_STRIP_CHART_600:
            m_wndChartWnd.SetGenericAxisStyle(TYPE_STRIP_CHART|m_wndChartWnd.GetGenericAxisStyle());
            m_eChartType = TYPE_STRIP_CHART;
            m_wndChartWnd.SetChartType(eChartType);
            break;
        case TYPE_STRIP_CHART_15_FILLED:
        case TYPE_STRIP_CHART_30_FILLED:
        case TYPE_STRIP_CHART_60_FILLED:
        case TYPE_STRIP_CHART_120_FILLED:
        case TYPE_STRIP_CHART_300_FILLED:
        case TYPE_STRIP_CHART_600_FILLED:
            m_wndChartWnd.SetGenericAxisStyle(TYPE_STRIP_CHART_FILLED|m_wndChartWnd.GetGenericAxisStyle());
            m_eChartType = TYPE_STRIP_CHART_FILLED;
            m_wndChartWnd.SetChartType(eChartType);
            break;
        default:
            m_wndChartWnd.SetChartType(m_eChartType = eChartType);
        }

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::SetDepth()                                                             */
/*                                                                                              */
/* Purpose : sets the depth of the chart for a 3D look                                          */
/*                                                                                              */
/* Inputs  : BYTE yDepth -> amount of depth desired                                             */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::SetDepth(BYTE yDepth) {
    
    if (TYPE_STRIP_CHART        ==m_eChartType||
        TYPE_STRIP_CHART_FILLED ==m_eChartType||
        TYPE_LINE               ==m_eChartType||
        TYPE_AREA               ==m_eChartType||
        TYPE_XY                 ==m_eChartType||
        TYPE_PIE                ==m_eChartType)
        return;
    
    m_wndChartWnd.SetDepth(yDepth); 
    
    if (::IsWindow(m_hWnd)) 
        m_wndChartWnd.Invalidate();
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::SetHorzRotation()                                                      */
/*                                                                                              */
/* Purpose : sets the amount of horo rotation of the chart for a 3D look                        */
/*                                                                                              */
/* Inputs  : BYTE yDepth -> amount of depth desired                                             */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::SetHorzRotation(double dHorzRotation) {
    
    if (TYPE_STRIP_CHART        ==m_eChartType||
        TYPE_STRIP_CHART_FILLED ==m_eChartType||
        TYPE_LINE               ==m_eChartType||
        TYPE_AREA               ==m_eChartType||
        TYPE_XY                 ==m_eChartType||
        TYPE_PIE                ==m_eChartType)
        return;
    
    m_wndChartWnd.SetHorzRotation(dHorzRotation); 
    
    if (::IsWindow(m_hWnd)) 
        m_wndChartWnd.Invalidate();
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::SetVertRotation()                                                      */
/*                                                                                              */
/* Purpose : sets the amount of vert rotation of the chart for a 3D look                        */
/*                                                                                              */
/* Inputs  : BYTE yDepth -> amount of depth desired                                             */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::SetVertRotation(double dVertRotation) {
    
    if (TYPE_STRIP_CHART        ==m_eChartType||
        TYPE_STRIP_CHART_FILLED ==m_eChartType||
        TYPE_LINE               ==m_eChartType||
        TYPE_AREA               ==m_eChartType||
        TYPE_XY                 ==m_eChartType||
        TYPE_PIE                ==m_eChartType)
        return;
    
    m_wndChartWnd.SetVertRotation(dVertRotation); 
    
    if (::IsWindow(m_hWnd)) 
        m_wndChartWnd.Invalidate();
    
    return;
    }
    
/////////////////////////////////////////////////////////////////////////////
// CChartCtrl message handlers

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::SetWindowColor()                                                       */
/*                                                                                              */
/* Purpose : sets the color of all chart control windows                                        */
/*                                                                                              */
/* Inputs  : COLORREF Color -> desired color                                                    */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::SetWindowColor(COLORREF Color) {
    
    m_wndChartWnd.SetWindowColor(Color);
	m_wndHeaderWnd.SetWindowColor(Color);
	m_wndFooterWnd.SetWindowColor(Color);
	m_wndLegendWnd.SetWindowColor(Color);

    return;
    }

int CChartCtrl::OnCreate(LPCREATESTRUCT lpCreateStruct) {
	
    if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	m_wndChartWnd.Create(NULL, NULL, WS_CHILD|WS_VISIBLE, CRect(0, 0, 0, 0), this, ID_CHART);
    m_wndChartWnd.SetFont(10, "Arial", 0/*BOLD|ITALIC|UNDERLINE*/);
    m_wndChartWnd.SetTextColor(RGB(255, 255, 255));
	m_wndChartWnd.SetWindowColor(RGB(0, 0, 0));
    
    m_wndHeaderWnd.Create(NULL, NULL, WS_CHILD|WS_VISIBLE, CRect(0, 0, 0, 0), this, ID_HEADER_TITLE);
    m_wndHeaderWnd.SetFont(10, "Arial", 0/*BOLD|ITALIC|UNDERLINE*/);
    m_wndHeaderWnd.SetTextColor(RGB(255, 255, 255));
    m_wndHeaderWnd.SetWindowColor(RGB(0, 0, 0));
	
    m_wndFooterWnd.Create(NULL, NULL, WS_CHILD|WS_VISIBLE, CRect(0, 0, 0, 0), this, ID_FOOTER_TITLE);
    m_wndFooterWnd.SetFont(10, "Arial", 0/*BOLD|ITALIC|UNDERLINE*/);
    m_wndFooterWnd.SetTextColor(RGB(255, 255, 255));
    m_wndFooterWnd.SetWindowColor(RGB(0, 0, 0));
	
    m_wndLegendWnd.Create(NULL, NULL, WS_CHILD|WS_VISIBLE, CRect(0, 0, 0, 0), this, ID_LEGEND);
    m_wndLegendWnd.SetFont(10, "Arial", 0/*BOLD|ITALIC|UNDERLINE*/);
    m_wndLegendWnd.SetTextColor(RGB(255, 255, 255));
    m_wndLegendWnd.SetWindowColor(RGB(0, 0, 0));
    m_wndLegendWnd.SetAutoHide(20, 10);
	
    return 0;
    }

void CChartCtrl::OnSize(UINT nType, int cx, int cy) {
	
    CWnd::OnSize(nType, cx, cy);
    _RecalculateAllWindows();
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::_RecalculateLegend()                                                   */
/*                                                                                              */
/* Purpose : based on how many items are in the legend as well as window orientation this       */
/*           function will set the window size                                                  */
/*                                                                                              */
/* Inputs  : CRect& WindowRect -> dimensions of the chart control rect                          */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::_RecalculateLegend(CRect& WindowRect) {

    /****The Legend Window****/
    if (m_bLegendVisible) {
        //we need to ask the legend what its dimensions are
        //this is based on both position and the number of
        //data series contained in the chart
        CRect Rect(m_LegendRect);
        if ((m_eLegendPosition==eLEFT||m_eLegendPosition==eRIGHT)&&m_bHeaderVisible)
            Rect.top += (long)(WindowRect.Height()*.1);
        if ((m_eLegendPosition==eLEFT||m_eLegendPosition==eRIGHT)&&m_bFooterVisible)
            Rect.bottom -= (long)(WindowRect.Height()*.1);
        
        m_wndLegendWnd.SetInitialWindowSize(&Rect);
        Rect.SetRectEmpty();
        m_wndLegendWnd.GetMinimumWindowRect(Rect);
        long lHeight(Rect.Height());
        lHeight += lHeight==0?0:20;
        long lWidth(Rect.Width());
        lWidth += lWidth==0?0:20;
        switch (m_eLegendPosition) {
            case eTOP :
                m_LegendRect.bottom = lHeight;
                break;
            case eBOTTOM :
                m_LegendRect.top = WindowRect.Height()-lHeight;
                break;
            case eLEFT : {
                m_LegendRect.right = lWidth;
                break;
                }
            case eRIGHT :
                m_LegendRect.left = WindowRect.Width()-lWidth;
                break;
            }
        switch (m_eLegendPosition) {
            case eLEFT :
            case eRIGHT :
                if (m_bHeaderVisible)
                    m_LegendRect.top = (long)(WindowRect.Height()*.1);
                if (m_bFooterVisible)
                    m_LegendRect.bottom = (long)(WindowRect.Height()*.9);
                break;
            }
        }
    else
        m_LegendRect.SetRectEmpty();
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::_RecalculateHeader()                                                   */
/*                                                                                              */
/* Purpose : based on window orientation this function will set the window size                 */
/*                                                                                              */
/* Inputs  : CRect& WindowRect -> dimensions of the chart control rect                          */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::_RecalculateHeader(CRect& WindowRect) {

    if (m_bLegendVisible&&m_bHeaderVisible) {
        switch (m_eLegendPosition) {
            case eTOP :
                m_HeaderRect.top = m_LegendRect.bottom;
                m_HeaderRect.bottom = m_HeaderRect.top + (long)(WindowRect.Height()*.1);
                break;
            case eBOTTOM :
            case eLEFT :
            case eRIGHT :
                m_HeaderRect.bottom = (long)(WindowRect.Height()*.1);
                break;
            }
        }
    else if (m_bHeaderVisible) {
        m_HeaderRect.bottom = (long)(WindowRect.Height()*.1);
        }
    else
        m_HeaderRect.SetRectEmpty();

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::_RecalculateFooter()                                                   */
/*                                                                                              */
/* Purpose : based on window orientation this function will set the window size                 */
/*                                                                                              */
/* Inputs  : CRect& WindowRect -> dimensions of the chart control rect                          */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::_RecalculateFooter(CRect& WindowRect) {

    if (m_bLegendVisible&&m_bFooterVisible) {
        switch (m_eLegendPosition) {
            case eBOTTOM :
                m_FooterRect.bottom = m_LegendRect.top;
                m_FooterRect.top = m_FooterRect.bottom - (long)(WindowRect.Height()*.1);
                break;
            case eTOP :
            case eLEFT :
            case eRIGHT :
                m_FooterRect.top = (long)(WindowRect.Height()*.9);
                break;
            }
        }
    else if (m_bFooterVisible) {
        m_FooterRect.top = (long)(WindowRect.Height()*.9);
        }
    else
        m_FooterRect.SetRectEmpty();

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::_RecalculateChart()                                                    */
/*                                                                                              */
/* Purpose : based on window orientation this function will set the window size                 */
/*                                                                                              */
/* Inputs  : CRect& WindowRect -> dimensions of the chart control rect                          */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::_RecalculateChart(CRect& WindowRect) {

    if (m_bLegendVisible) {
        switch (m_eLegendPosition) {
            case eLEFT :
                m_ChartRect.left = m_LegendRect.right;
                break;
            case eRIGHT :
                m_ChartRect.right = m_LegendRect.left;
                break;
            case eTOP :
                m_ChartRect.top = m_LegendRect.bottom;
                break;
            case eBOTTOM :
                m_ChartRect.bottom = m_LegendRect.top;
                break;
            }
        }

    if (m_bHeaderVisible)
        m_ChartRect.top = m_HeaderRect.bottom;
    if (m_bFooterVisible)
        m_ChartRect.bottom = m_FooterRect.top;
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::_RecalculateAllWindows()                                               */
/*                                                                                              */
/* Purpose : recalculates all window components for the chart control                           */
/*                                                                                              */
/* Inputs  : CRect* pRect -> pointer to the rect to use for recalculating all windows           */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::_RecalculateAllWindows(CRect* pRect/*=NULL*/) {
    
    if (!IsWindow(m_hWnd))
        return;

    CClientDC DC(this);

    CRect WindowRect;
    GetClientRect(&WindowRect);
    
    if (GetStyle()&RAISED_BORDER)
        WindowRect.DeflateRect(2, 2, 2, 2);

    if (pRect)
        WindowRect = *pRect;
    
    m_ChartRect = m_LegendRect = m_FooterRect = m_HeaderRect = WindowRect;

    /****The Legend Window****/
    m_wndLegendWnd.SetInitialWindowSize(&m_LegendRect);
    _RecalculateLegend(WindowRect);
    
    if (m_wndLegendWnd.m_hWnd)
        m_wndLegendWnd.SetWindowPos(NULL, m_LegendRect.left, m_LegendRect.top, m_LegendRect.Width(), m_LegendRect.Height(), SWP_SHOWWINDOW);
    /****The Legend Window****/
    
    /****The Header Window****/
    _RecalculateHeader(WindowRect);

    if (m_wndHeaderWnd.m_hWnd)
        m_wndHeaderWnd.SetWindowPos(NULL, m_HeaderRect.left, m_HeaderRect.top, m_HeaderRect.Width(), m_HeaderRect.Height(), SWP_SHOWWINDOW);
    /****The Header Window****/
    
    /****The Footer Window****/
    _RecalculateFooter(WindowRect);

    if (m_wndFooterWnd.m_hWnd)
        m_wndFooterWnd.SetWindowPos(NULL, m_FooterRect.left, m_FooterRect.top, m_FooterRect.Width(), m_FooterRect.Height(), SWP_SHOWWINDOW);
    /****The Footer Window****/
    
    /****The Chart Window****/
    _RecalculateChart(WindowRect);

    if (m_wndChartWnd.m_hWnd)
        m_wndChartWnd.SetWindowPos(NULL, m_ChartRect.left, m_ChartRect.top, m_ChartRect.Width(), m_ChartRect.Height(), SWP_SHOWWINDOW);
    /****The Chart Window****/
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::SetAxisScale()                                                         */
/*                                                                                              */
/* Purpose : sets the scale for the specified axis, use of this function will turn off          */
/*           AUTO_SCALE if it is currently set for the specified axis                           */
/*                                                                                              */
/* Inputs  : DWORD dwAxis -> the axis to set                                                    */
/*           double dMin -> minimum setting                                                     */
/*           double dMax -> maximum setting                                                     */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::SetAxisScale(enum AXIS eAxis, double dMin, double dMax) {

    DWORD dwStyle = m_wndChartWnd.GetAxisStyles(eAxis) & ~eAUTO_SCALE;
    m_wndChartWnd.SetAxisStyles(eAxis, dwStyle);

    m_wndChartWnd.SetAxisScale(eAxis, dMin, dMax);
    m_wndChartWnd.Invalidate();
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::_SetAxisStyle()                                                        */
/*                                                                                              */
/* Purpose : called by SetAxisStyleX() and SetAxisStyleY(). sets the axis style for the         */
/*           specified axis (embedded in dweStyle).                                             */
/*                                                                                              */
/* Inputs  : DWORD dwStyle -> the style to set                                                  */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::_SetAxisStyle(DWORD dwStyle) {

    enum AXIS eAxis = (AXIS)(dwStyle&X_AXIS);
    if (!eAxis)
        eAxis = Y_AXIS;
    
    //if (!eAxis)
    //    eAxis = Z_AXIS;

    m_wndChartWnd.SetAxisStyles(eAxis, dwStyle);
    
    if (eAUTO_SCALE&dwStyle)
        _AutoScale(dwStyle);

    /*if (::IsWindow(m_hWnd))
        m_wndChartWnd.Invalidate();*/
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::_AutoScale()                                                           */
/*                                                                                              */
/* Purpose : called to rescale the chart based on the axis                                      */
/*                                                                                              */
/* Inputs  : DWORD dwStyle -> style contains the axis                                           */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::_AutoScale(DWORD dwStyle) {

    /*if (m_eChartType==TYPE_ROTATED_PIE||
        m_eChartType==TYPE_PIE)
        return;*/

    double dMin(0);
    double dMax(0);

    if (X_AXIS&dwStyle) {
        GetXAxisRange(dMin, dMax);
        if (eFORCE_ZERO&dwStyle)
            dMin = 0;
        
        //for now we will always set the bottom to ZERO
        dMin = 0;

        //for now we will always set the bottom to ZERO, so shave 1 off the max
        if (dMax>1)
            dMax = AutoScale(dMax-1, MAX);
        else
            dMax = AutoScale(dMax, MAX);
        
        if (TYPE_LINE               ==m_eChartType||
            TYPE_AREA               ==m_eChartType) {
            dMax = 0;
            for (int i(0);i<m_wndChartWnd.m_DataSeriesArray.GetCount();i++) {
                dMin = m_wndChartWnd.m_DataSeriesArray.GetNumOfDataPoints(i);
                dMax = dMax>dMin?dMax:dMin;
                }
            dMax -= 1;
            dMin = 0;
            
            dMax = AutoScale(dMax, MAX);

            m_wndChartWnd.SetAxisScale(X_AXIS, dMin, dMax);
            m_wndChartWnd.SetScaleStep(X_AXIS, dMax/10, dMax/5);
            }
        else if (TYPE_STRIP_CHART        ==m_eChartType||
                 TYPE_STRIP_CHART_FILLED ==m_eChartType) {
            GetXAxisRange(dMin, dMax);
            
            /****see if we have any data points****/
            if (dMin>dMax+DBL_EPSILON) {
                CTime TTime = CTime::GetCurrentTime();
                dMin = (double)TTime.GetTime();
                dMax = dMin;
                }
            /****see if we have any data points****/
                
            m_wndChartWnd.SetAxisScale(X_AXIS, dMin, dMax);
            m_wndChartWnd.SetScaleStep(X_AXIS, 1, 10);
            }
        }

    if (Y_AXIS&dwStyle) {
        GetYAxisRange(dMin, dMax);
        if (eFORCE_ZERO&dwStyle)
            dMin = 0;
        
        dMin = AutoScale(dMin, MIN);
        dMax = AutoScale(dMax, MAX);

        //for now we will always set the bottom to ZERO
        //dMin = 0;
        
        m_wndChartWnd.SetAxisScale(Y_AXIS, dMin, dMax);
        m_wndChartWnd.SetScaleStep(Y_AXIS, dMax/10, dMax/5);
        }

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::UpdateWindow()                                                         */
/*                                                                                              */
/* Purpose : updates all chart window components and forces a complete redraw via a forced      */
/*           WM_SIZE message                                                                    */
/*                                                                                              */
/* Inputs  : NONE                                                                               */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::UpdateWindow() {

    //setting the styles causes some attributes to be adjusted immediately
    //let's reset them now and cause a refresh this way...
    SetAxisStyleX(GetAxisStyleX());
    SetAxisStyleY(GetAxisStyleY());

    m_wndHeaderWnd.UpdateWindow();
    m_wndFooterWnd.UpdateWindow();
    m_wndLegendWnd.UpdateWindow();
    m_wndChartWnd.UpdateWindow();

    m_wndChartWnd.DrawChart();

    //force OnSize() to be called for the whole control
    //sometimes not everything is drawn correctly the first time
    CRect Rect;
    GetClientRect(&Rect);
    SendMessage(WM_SIZE, 0, MAKELPARAM(Rect.Width(), Rect.Height()));

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::Invalidate()                                                           */
/*                                                                                              */
/* Purpose : invalidates all chart window components and forces a complete redraw via a forced  */
/*           WM_SIZE message                                                                    */
/*                                                                                              */
/* Inputs  : BOOL bErase -> TRUE if an erase operation should take place                        */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::Invalidate(BOOL bErase/*=TRUE*/) {
    
    m_wndHeaderWnd.Invalidate(bErase);
    m_wndFooterWnd.Invalidate(bErase);
    m_wndLegendWnd.Invalidate(bErase);
    m_wndChartWnd.Invalidate(bErase);
    
    if (bErase) {
        //force OnSize() to be called for the whole control
        //sometimes not everything is drawn correctly the first time
        CRect Rect;
        GetClientRect(&Rect);
        SendMessage(WM_SIZE, 0, MAKELPARAM(Rect.Width(), Rect.Height()));
        }

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::SetHeaderText()                                                        */
/*                                                                                              */
/* Purpose : called to set the text of one of the three fields of the header                    */
/*                                                                                              */
/* Inputs  : CHART_WINDOW_POSITION Position -> field to set                                     */
/*           CString& Text -> text to set                                                       */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::SetHeaderText(CHART_WINDOW_POSITION Position, CString& Text) {
    
    switch (Position) {
        case eLEFT :
            m_wndHeaderWnd.SetLText(Text);
            break;
        case eMIDDLE :
            m_wndHeaderWnd.SetMText(Text);
            break;
        case eRIGHT :
            m_wndHeaderWnd.SetRText(Text);
        }

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::SetHeaderText()                                                        */
/*                                                                                              */
/* Purpose : called to set the text of one of the three fields of the header                    */
/*                                                                                              */
/* Inputs  : CHART_WINDOW_POSITION Position -> field to set                                     */
/*           CString& Text -> text to set                                                       */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::SetHeaderText(CHART_WINDOW_POSITION Position, char* pText) {
    
    CString Text(pText);
    SetHeaderText(Position, Text);
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::SetFooterText()                                                        */
/*                                                                                              */
/* Purpose : called to set the text of one of the three fields of the header                    */
/*                                                                                              */
/* Inputs  : CHART_WINDOW_POSITION Position -> field to set                                     */
/*           CString& Text -> text to set                                                       */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::SetFooterText(CHART_WINDOW_POSITION Position, CString& Text) {
    
    switch (Position) {
        case eLEFT :
            m_wndFooterWnd.SetLText(Text);
            break;
        case eMIDDLE :
            m_wndFooterWnd.SetMText(Text);
            break;
        case eRIGHT :
            m_wndFooterWnd.SetRText(Text);
        }
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::SetFooterText()                                                        */
/*                                                                                              */
/* Purpose : called to set the text of one of the three fields of the header                    */
/*                                                                                              */
/* Inputs  : CHART_WINDOW_POSITION Position -> field to set                                     */
/*           CString& Text -> text to set                                                       */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::SetFooterText(CHART_WINDOW_POSITION Position, char* pText) {

    CString Text(pText);
    SetFooterText(Position, Text);
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::AddDataPoint()                                                         */
/*                                                                                              */
/* Purpose : called to add a data point to the chart                                            */
/*                                                                                              */
/* Inputs  : CDataPoint* pDataPoint -> data point to add                                        */
/*           int nDataSeries -> series to which this data point belongs to                      */
/*                                                                                              */
/* Outputs : BOOL <- TRUE if a data point was removed from the series, FALSE otherwise, can     */
/*           only happen when in strip chart mode                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7JUN02      initial version                                            */
/* Scott Pelger          27JUN02     don't add a point legend if chart type is any strip chart  */
/*                                                                                              */
/************************************************************************************************/
BOOL CChartCtrl::AddDataPoint(CDataPoint* pDataPoint, int nDataSeries/*=0*/) {
    
    //if we are data series 0 and not a strip chart then add a point legend item
    if (!nDataSeries&&
        !(TYPE_STRIP_CHART       ==m_eChartType||
          TYPE_STRIP_CHART_FILLED==m_eChartType))
        m_wndLegendWnd.AddPointItem(pDataPoint->m_sCaption, pDataPoint->m_crColor); 
    
    BOOL bRemoved = m_wndChartWnd.m_DataSeriesArray.AddDataPoint(pDataPoint, nDataSeries);

    //if we are data series 0 and not a strip chart then remove a point legend item if a point
    //was removed, kind of redundant of a check since a point can only be automatically
    //removed if the chart style is any strip type
    if (!nDataSeries&&bRemoved&&
        !(TYPE_STRIP_CHART       ==m_eChartType||
          TYPE_STRIP_CHART_FILLED==m_eChartType))
        m_wndLegendWnd.RemovePointItem(0);

    m_wndChartWnd.NotifyRemovedDataPoint(bRemoved);
    
    return bRemoved;
    }

void CChartCtrl::OnLButtonDblClk(UINT nFlags, CPoint point) {
		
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

void CChartCtrl::OnRButtonDown(UINT nFlags, CPoint point) {
	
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

void CChartCtrl::OnPaint() {
	
    //return;
    CPaintDC dc(this);
	
    if (GetStyle()&RAISED_BORDER) {
        CRect Rect;
        GetClientRect(&Rect);
        dc.DrawEdge(&Rect, BDR_SUNKENINNER|BDR_SUNKENOUTER, BF_RECT);
        }
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::ExportBMPToFile()                                                      */
/*                                                                                              */
/* Purpose : exports the chart as an image to a .bmp file                                       */
/*                                                                                              */
/* Inputs  : CString* pFileName -> file name for new .bmp image                                 */
/*                                                                                              */
/* Outputs : BOOL <- TRUE if fails                                                              */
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
BOOL CChartCtrl::ExportBMPToFile(CString* pFileName) {
    
    CClientDC dc(this);
	CBitmap     EntirePlotBitmap;
    CBitmap     MemBitmap;
    CRect       rcClient;

    /***prepare the bitmap for the entire plot****/
    GetClientRect(&rcClient);
    CMemDCChart* pEntireMemDC = new CMemDCChart(&dc, &rcClient, &EntirePlotBitmap);
    /***prepare the bitmap for the entire plot****/
    
    /****draw the header and stick it into the entire bmp****/
    CMemDCChart* pMemDC = new CMemDCChart(&dc, &m_HeaderRect, &MemBitmap);
    m_wndHeaderWnd.Draw(pMemDC);
    pEntireMemDC->BitBlt(m_HeaderRect.left, m_HeaderRect.top, m_HeaderRect.Width(), m_HeaderRect.Height(), pMemDC, 0, 0, SRCCOPY);
    delete pMemDC;
    MemBitmap.DeleteObject();
    /****draw the header and stick it into the entire bmp****/

    /****draw the plot and stick it into the entire bmp****/
    pMemDC = new CMemDCChart(&dc, &m_ChartRect, &MemBitmap);
    m_wndChartWnd.Draw(pMemDC);
    pEntireMemDC->BitBlt(m_ChartRect.left, m_ChartRect.top, m_ChartRect.Width(), m_ChartRect.Height(), pMemDC, 0, 0, SRCCOPY);
    delete pMemDC;
    MemBitmap.DeleteObject();
    /****draw the plot and stick it into the entire bmp****/

    /****draw the legend and stick it into the entire bmp****/
    pMemDC = new CMemDCChart(&dc, &m_LegendRect, &MemBitmap);
    m_wndLegendWnd.Draw(pMemDC);
    pEntireMemDC->BitBlt(m_LegendRect.left, m_LegendRect.top, m_LegendRect.Width(), m_LegendRect.Height(), pMemDC, 0, 0, SRCCOPY);
    delete pMemDC;
    MemBitmap.DeleteObject();
    /****draw the legend and stick it into the entire bmp****/

    /****draw the footer and stick it into the entire bmp****/
    pMemDC = new CMemDCChart(&dc, &m_FooterRect, &MemBitmap);
    m_wndFooterWnd.Draw(pMemDC);
    pEntireMemDC->BitBlt(m_FooterRect.left, m_FooterRect.top, m_FooterRect.Width(), m_FooterRect.Height(), pMemDC, 0, 0, SRCCOPY);
    delete pMemDC;
    MemBitmap.DeleteObject();
    /****draw the footer and stick it into the entire bmp****/

    HANDLE hDIB = DDBToDIB(EntirePlotBitmap, BI_RGB, pEntireMemDC->GetCurrentPalette());

    delete pEntireMemDC;

    if (hDIB)
        return WriteDIB(pFileName, hDIB);
    else
        ASSERT(FALSE);

    return TRUE;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::DDBToDIB()                                                             */
/*                                                                                              */
/* Purpose : converts a device dependent bitmap to a device independent bitmap                  */
/*                                                                                              */
/* Inputs  : CBitmap& pBitmap -> bitmap to convert                                              */
/*           DWORD dwCompression -> compression to employ                                       */
/*           CPalette* pPal -> palette for this bitmap to best make the conversion              */
/*                                                                                              */
/* Outputs : HANDLE <- handle to the converted bitmap                                           */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 24SEP02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          24SEP02     initial version, credit goes to Zafir Anjum via            */
/*                                   CodeGuru.com for providving this code                      */
/*                                                                                              */
/************************************************************************************************/
HANDLE CChartCtrl::DDBToDIB(CBitmap& pBitmap, DWORD dwCompression, CPalette* pPal) {

	BITMAP              bm;
	BITMAPINFOHEADER    bi;
	LPBITMAPINFOHEADER 	lpbi;
	DWORD               dwLen;
	HANDLE              hDIB;
	HANDLE              handle;
	HDC                 hDC;
	HPALETTE            hPal;


	ASSERT (pBitmap.GetSafeHandle());

	// The function has no arg for bitfields
	if (dwCompression==BI_BITFIELDS)
		return NULL;

	// If a palette has not been supplied use defaul palette
	hPal = (HPALETTE)pPal->GetSafeHandle();
	
    if (!hPal)
		hPal = (HPALETTE)GetStockObject(DEFAULT_PALETTE);

	// Get bitmap information
	pBitmap.GetObject(sizeof(bm),(LPSTR)&bm);

	// Initialize the bitmapinfoheader
	bi.biSize		= sizeof(BITMAPINFOHEADER);
	bi.biWidth		= bm.bmWidth;
	bi.biHeight 		= bm.bmHeight;
	bi.biPlanes 		= 1;
	bi.biBitCount		= bm.bmPlanes * bm.bmBitsPixel;
	bi.biCompression	= dwCompression;
	bi.biSizeImage		= 0;
	bi.biXPelsPerMeter	= 0;
	bi.biYPelsPerMeter	= 0;
	bi.biClrUsed		= 0;
	bi.biClrImportant	= 0;

	// Compute the size of the  infoheader and the color table
	int nColors = (1<<bi.biBitCount);
	if (nColors>256)
		nColors = 0;

	dwLen = bi.biSize + nColors * sizeof(RGBQUAD);

	// We need a device context to get the DIB from
    hDC = ::GetDC(NULL);
	hPal = SelectPalette(hDC, hPal, FALSE);
	RealizePalette(hDC);

	// Allocate enough memory to hold bitmapinfoheader and color table
	hDIB = GlobalAlloc(GMEM_FIXED, dwLen);

	if (!hDIB) {
		SelectPalette(hDC, hPal, FALSE);
        ::ReleaseDC(NULL, hDC);
		return NULL;
        }

	lpbi = (LPBITMAPINFOHEADER)hDIB;

	*lpbi = bi;

	// Call GetDIBits with a NULL lpBits param, so the device driver 
	// will calculate the biSizeImage field 
	GetDIBits(hDC, (HBITMAP)pBitmap.GetSafeHandle(), 0L, (DWORD)bi.biHeight, (LPBYTE)NULL, (LPBITMAPINFO)lpbi, (DWORD)DIB_RGB_COLORS);

	bi = *lpbi;

	// If the driver did not fill in the biSizeImage field, then compute it
	// Each scan line of the image is aligned on a DWORD (32bit) boundary
	if (bi.biSizeImage == 0) {
		bi.biSizeImage = ((((bi.biWidth * bi.biBitCount) + 31) & ~31) / 8) * bi.biHeight;

		// If a compression scheme is used the result may infact be larger
		// Increase the size to account for this.
		if (dwCompression != BI_RGB)
			bi.biSizeImage = (bi.biSizeImage * 3) / 2;
        }

	// Realloc the buffer so that it can hold all the bits
	dwLen += bi.biSizeImage;
	if (handle = GlobalReAlloc(hDIB, dwLen, GMEM_MOVEABLE))
		hDIB = handle;
	else {
		GlobalFree(hDIB);

		// Reselect the original palette
		SelectPalette(hDC, hPal, FALSE);
		::ReleaseDC(NULL, hDC);
		return NULL;
        }

	// Get the bitmap bits
	lpbi = (LPBITMAPINFOHEADER)hDIB;

	// FINALLY get the DIB
	BOOL bGotBits = GetDIBits( hDC, (HBITMAP)pBitmap.GetSafeHandle(),
				0L,				// Start scan line
				(DWORD)bi.biHeight,		// # of scan lines
				(LPBYTE)lpbi 			// address for bitmap bits
				+ (bi.biSize + nColors * sizeof(RGBQUAD)),
				(LPBITMAPINFO)lpbi,		// address of bitmapinfo
				(DWORD)DIB_RGB_COLORS);		// Use RGB for color table

	if (!bGotBits) {
		GlobalFree(hDIB);
		
		SelectPalette(hDC, hPal, FALSE);
		::ReleaseDC(NULL, hDC);
		return NULL;
        }

	SelectPalette(hDC, hPal, FALSE);
	
    ::ReleaseDC(NULL, hDC);
	
    return hDIB;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::WriteDIB()                                                             */
/*                                                                                              */
/* Purpose : writes a DIB to a file                                                             */
/*                                                                                              */
/* Inputs  : CString* pFileName -> file name for storage                                        */
/*           HANDLE hDIB -> handle to the bitmap                                                */
/*                                                                                              */
/* Outputs : BOOL <- TRUE if fails                                                              */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 24SEP02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          24SEP02     initial version                                            */
/* Scott Pelger          24SEP02     initial version, credit goes to Zafir Anjum via            */
/*                                   CodeGuru.com for providving this code                      */
/*                                                                                              */
/************************************************************************************************/
BOOL CChartCtrl::WriteDIB(CString* pFileName, HANDLE hDIB) {
	
    BITMAPFILEHEADER	hdr;
	LPBITMAPINFOHEADER	lpbi;

	if (!hDIB)
		return TRUE;

	CFile file;
	if (!file.Open(*pFileName, CFile::modeWrite|CFile::modeCreate))
		return TRUE;

	lpbi = (LPBITMAPINFOHEADER)hDIB;

	int nColors = 1 << lpbi->biBitCount;

	// Fill in the fields of the file header 
	hdr.bfType      = ((WORD) ('M' << 8) | 'B');	// is always "BM"
	hdr.bfSize      = GlobalSize (hDIB) + sizeof( hdr );
	hdr.bfReserved1 = 0;
	hdr.bfReserved2 = 0;
	hdr.bfOffBits   = (DWORD) (sizeof( hdr ) + lpbi->biSize + nColors * sizeof(RGBQUAD));

	// Write the file header 
	file.Write(&hdr, sizeof(hdr));

	// Write the DIB header and the bits 
	file.Write(lpbi, GlobalSize(hDIB));

	return FALSE;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: CChartCtrl::SetFont()                                                              */
/*                                                                                              */
/* Purpose : sets the font for this window                                                      */
/*                                                                                              */
/* Inputs  : BYTE byPointSize -> size of the font                                               */
/*           char* psFontName -> name of the font                                               */
/*           BYTE yStyle -> styles to be applied to the font                                    */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 02JAN03     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          02JAN03     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void CChartCtrl::SetFont(int nPointSize, char* pFontName, BYTE yStyle) {
    
    m_wndChartWnd.SetFont(nPointSize, pFontName, yStyle);
    m_wndHeaderWnd.SetFont(nPointSize, pFontName, yStyle);
    m_wndFooterWnd.SetFont(nPointSize, pFontName, yStyle);
    m_wndLegendWnd.SetFont(nPointSize, pFontName, yStyle);

    return;
    }

//***********************************************************************************************
// END OF FILE
// $Log: /Surveyor/GuiLib/ChartCtrl.cpp $
// 
// 3     9/27/02 4:07p Scott.pelger
// in process of adding printing functionality
// 
// 2     9/25/02 8:55a Scott.pelger
// updated chart code to provide image exportation as bmp file
// 
// 1     8/30/02 3:05p Scott.pelger
// initial version
//***********************************************************************************************

