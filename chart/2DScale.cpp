/************************************************************************************************
// $Header: /Surveyor/GuiLib/2DScale.cpp 1     8/30/02 3:05p Scott.pelger $
//***********************************************************************************************
/************************************************************************************************/
/*                                                                                              */
/* File    : 2DScale.cpp                                                                        */
/*                                                                                              */
/* Purpose : interface for the Axis in the CChartCtrl                                           */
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
#include "2DScale.h"
#include "math.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

using namespace nsChart;

extern COLORREF SubdueColor(COLORREF Color);

C2DScale::C2DScale(BOOL bXAxis/*=TRUE*/, BOOL bYAxis/*=TRUE*/) :
    m_bXAxis(bXAxis),
    m_bYAxis(bYAxis),
    m_dXMin(0),
    m_dXMax(10),
    m_dYMin(0),
    m_dYMax(10),
    m_dPrevYMin(0),
    m_dPrevYMax(10),
    m_dXOffset(0),
    m_dYOffset(0),
    m_dMinorStepX(1),
    m_dMajorStepX(5),
    m_dMajorStepXDraw(5),
    m_dMinorStepY(1),
    m_dMajorStepY(5),
    m_dMajorStepYDraw(5),
    m_dwXStyle(eTICK_MAJOR|eTICK_OUTSIDE|eTICK_TEXT|eGRAT_MAJOR|eAXIS_BOTTOM),
    m_dwYStyle(eTICK_MAJOR|eTICK_OUTSIDE|eTICK_TEXT|eGRAT_MAJOR|eAXIS_LEFT|eZERO_AXIS),
    m_dwGenericStyle(eNONE),
    m_pRect(NULL),
    m_yDepth(30),
    m_dHorzRotation(30),
    m_dVertRotation(30),
    m_sXAxisText(),
    m_sYAxisText(),
    m_FullRect(0, 0, 0, 0),
    m_sXAxisFormat("%f"),
    m_sYAxisFormat("%f"),
    m_bRemoved(FALSE),
    m_LineColor(RGB(255, 255, 255)),
    m_ChartFillColor(RGB(255, 255, 255)+1) {
    
    m_Pen.CreatePen(PS_SOLID, 1, m_LineColor);
    
    return;
    }

C2DScale::~C2DScale() {
    
    m_Pen.DeleteObject();
    m_pRect = NULL;

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::SetLineColor()                                                           */
/*                                                                                              */
/* Purpose : resets the color of the line                                                       */
/*                                                                                              */
/* Inputs  : COLORREF LineColor -> new line color                                               */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 11JUN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          11JUN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::SetLineColor(COLORREF LineColor) {

    m_Pen.DeleteObject();
    m_Pen.CreatePen(PS_SOLID, 1, m_LineColor = LineColor);

    return;
    }
    
/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::DrawAxis()                                                               */
/*                                                                                              */
/* Purpose : draws all aspects of the axes                                                      */
/*                                                                                              */
/* Inputs  : CDC* pDC -> the CDC to draw with                                                   */
/*           CRect* pRect -> the confining rect to draw in, while this function executes the    */
/*           rect will be reduced in size to further limit data to the space defined by the axes */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/* Scott Pelger          11JUN02     setting the text color                                     */
/* Scott Pelger          06AUG02     removed plot fill, moved to _DrawAxis()                    */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::DrawAxis(CMemDCChart* pDC, CRect* pRect, void* pCallbackFunc, __time64_t offset) {

    pDC->SelectObject(&m_Pen);
    pDC->SelectObject(m_pFont);

    if (*pRect==CRect(0, 0, 0, 0)) {
        ASSERT(FALSE);
        return;
        }
    else {
        m_pRect = pRect;
        m_FullRect = *pRect;
        m_pDC = (CMemDCChart*)pDC;
        m_pDC->SetTextColor(m_LineColor);
        }

    if (DRAW&m_dwGenericStyle) {
        WORD wMaxWidthXAxis(0);
        WORD wMaxWidthYAxis(0);
        int nXAxisOffset(0);
        int nYAxisOffset(0);
        CRect TickRectX(0, 0, 0, 0);
        CRect TickRectY(0, 0, 0, 0);
        _SetDrawingArea(wMaxWidthXAxis, wMaxWidthYAxis, nXAxisOffset, nYAxisOffset, &TickRectX, &TickRectY, pCallbackFunc, offset);
        
        //draw all parts of the grid now
        _DrawTickText(wMaxWidthXAxis, wMaxWidthYAxis, nXAxisOffset, nYAxisOffset, &TickRectX, &TickRectY, pCallbackFunc, offset);
        _DrawAxis();
        _DrawGraticules();
        _DrawTickMarks();
        }

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::_SetDrawingArea()                                                        */
/*                                                                                              */
/* Purpose : sets up the plot area rect based on the range of axis labels and axis text         */
/*                                                                                              */
/* Inputs  : WORD& wMaxWidthXAxis -> max width of the X axis text                               */
/*           WORD& wMaxWidthYAxis -> max width of the X axis text                               */
/*           int& nXAxisOffset -> offset due to axis text                                       */
/*           int& nYAxisOffset -> offset due to axis text                                       */
/*           CRect* pTickRectX -> bounding rect to draw in                                      */
/*           CRect* pTickRectY -> bounding rect to draw in                                      */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 4JUN02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          4JUN02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::_SetDrawingArea(WORD& wMaxWidthXAxis, WORD& wMaxWidthYAxis, int& nXAxisOffset, int& nYAxisOffset, CRect* pTickRectX, CRect* pTickRectY, void* pCallbackFunc, __time64_t offset) {

    double dStepX(m_dXMin);
    double dStepY(m_dYMin);
    CString TickText;
    
    /****first, determine how tall the text will be as well as the widest label****/
    while (dStepX<=m_dXMax) {
		if (pCallbackFunc) {
			((func_callbackfunc)pCallbackFunc)(dStepX, offset, TickText);
		} else {
			if (TYPE_STRIP_CHART&m_dwGenericStyle||
	            TYPE_STRIP_CHART_FILLED&m_dwGenericStyle) {
				CTime TTime = (long)dStepX;
				TickText = TTime.Format(m_sXAxisFormat);
				}
			else
	            TickText.Format(m_sXAxisFormat, dStepX-m_dXOffset);
		}        
        pTickRectX->SetRectEmpty();
        m_pDC->DrawText(TickText, pTickRectX, DT_CALCRECT);
        wMaxWidthXAxis = wMaxWidthXAxis>pTickRectX->Width()?wMaxWidthXAxis:pTickRectX->Width();
        if (TYPE_STRIP_CHART&m_dwGenericStyle||
            TYPE_STRIP_CHART_FILLED&m_dwGenericStyle)
            dStepX += 1;
        else
            dStepX += m_dMajorStepX;
        }
    
    while (dStepY<=m_dYMax) {
        pTickRectY->SetRectEmpty();
        TickText.Format(m_sYAxisFormat, dStepY-m_dYOffset);
        m_pDC->DrawText(TickText, pTickRectY, DT_CALCRECT);
        wMaxWidthYAxis = wMaxWidthYAxis>pTickRectY->Width()?wMaxWidthYAxis:pTickRectY->Width();
        dStepY += m_dMajorStepY;
        }
    /****first, determine how tall the text will be as well as the widest label****/
    
    /****now, readjust the rect to compensate for the needed space that the labels will occupy****/
    if (m_dwYStyle&eTICK_TEXT) {
        if (m_dwYStyle&eAXIS_LEFT) {
            m_pRect->left += wMaxWidthYAxis + pTickRectY->Height();
            m_pRect->right -= wMaxWidthXAxis/2;
            }
        else {
            m_pRect->right -= wMaxWidthYAxis + pTickRectY->Height();
            m_pRect->left += wMaxWidthXAxis/2;
            }
        }
    else if (m_dwXStyle&eTICK_TEXT) { 
        m_pRect->left += wMaxWidthXAxis/2;
        m_pRect->right -= wMaxWidthXAxis/2;
        }
    /****now, readjust the rect to compensate for the needed space that the labels will occupy****/
    
    _PrintAxisText(nXAxisOffset, nYAxisOffset);
    
    /****now, adjust the top/bottom to compensate for x axis location****/
    if (m_dwXStyle&eAXIS_BOTTOM&&m_dwXStyle&eTICK_TEXT) {
        m_pRect->bottom -= pTickRectX->Height()*2;
        m_pRect->top += m_dwYStyle&eTICK_TEXT?pTickRectY->Height():0;
        }
    else if (m_dwXStyle&eTICK_TEXT) {
        m_pRect->bottom -= m_dwYStyle&eTICK_TEXT?pTickRectY->Height():0;
        m_pRect->top += pTickRectX->Height()*2;
        }
    /****now, adjust the top/bottom to compensate for x axis location****/
    
    int nLabels((int)((m_dXMax-m_dXMin)/m_dMajorStepX));
    
    if (TYPE_STRIP_CHART&m_dwGenericStyle||
        TYPE_STRIP_CHART_FILLED&m_dwGenericStyle) {
        m_dMajorStepXDraw = 1;
        nLabels = (int)((m_dXMax-m_dXMin)/m_dMajorStepXDraw);
        }
    else
        m_dMajorStepXDraw = m_dMajorStepX;
    
    while (wMaxWidthXAxis*nLabels>_XValueToPixel(m_dXMax)-_XValueToPixel(m_dXMin)&&nLabels>0) {
        m_dMajorStepXDraw = m_dMajorStepXDraw*2;
        nLabels = (int)((m_dXMax-m_dXMin)/m_dMajorStepXDraw);
        }

    nLabels = (int)((m_dYMax-m_dYMin)/m_dMajorStepY);
    m_dMajorStepYDraw = m_dMajorStepY;
    while (pTickRectY->Height()*1.5*nLabels>_YValueToPixel(m_dYMin)-_YValueToPixel(m_dYMax)&&nLabels>0) {
        m_dMajorStepYDraw = m_dMajorStepYDraw*2;
        nLabels = (int)((m_dYMax-m_dYMin)/m_dMajorStepYDraw);
        }
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::_PrintXAxisLabelText()                                                   */
/*                                                                                              */
/* Purpose : draws the text for each axis, resizes the confining rect to further confine the data */
/*                                                                                              */
/* Inputs  : CRect* pTickRectX -> bounding rect to draw in                                      */
/*           double dStepX -> value to print                                                    */
/*           int nOffset -> anount of offset due to axis text                                   */
/*           WORD wVertOffset -> anount of offset due to axis text                              */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::_PrintXAxisLabelText(CRect* pTickRectX, double dStepX, int nOffset, WORD wVertOffset, void* pCallbackFunc, __time64_t offset) {
    
    dStepX -= m_dXOffset;

    CTime TTime = (long)dStepX;
    CString TickText;

	if (pCallbackFunc) {
		CString out = "";
		((func_callbackfunc)pCallbackFunc)(dStepX, offset, TickText);
	} else {
		if (TYPE_STRIP_CHART&m_dwGenericStyle||
			TYPE_STRIP_CHART_FILLED&m_dwGenericStyle)
			TickText = TTime.Format(m_sXAxisFormat);
		else
			TickText.Format(m_sXAxisFormat, dStepX);
	}
    
    int nRight(pTickRectX->right);
    pTickRectX->SetRectEmpty();
    m_pDC->DrawText(TickText, pTickRectX, DT_CALCRECT);
    pTickRectX->OffsetRect(_XValueToPixel(dStepX)-pTickRectX->Width()/2+nOffset, wVertOffset);
    
    if (nRight+10>=pTickRectX->left) {
        pTickRectX->SetRectEmpty();
        return;
        }
    
    m_pDC->DrawText(TickText, pTickRectX, DT_CENTER|DT_VCENTER);
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::_DrawTickText()                                                          */
/*                                                                                              */
/* Purpose : draws the text for each axis, resizes the confining rect to further confine the data */
/*                                                                                              */
/* Inputs  : WORD wMaxWidthXAxis -> max width of the X axis text                                */
/*           WORD wMaxWidthYAxis -> max width of the X axis text                                */
/*           int nXAxisOffset -> offset due to axis text                                        */
/*           int nYAxisOffset -> offset due to axis text                                        */
/*           CRect* pTickRectX -> bounding rect to draw in                                      */
/*           CRect* pTickRectY -> bounding rect to draw in                                      */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::_DrawTickText(WORD wMaxWidthXAxis, WORD wMaxWidthYAxis, int nXAxisOffset, int nYAxisOffset, CRect* pTickRectX, CRect* pTickRectY, void* pCallbackFunc, __time64_t offset) {
    
    if (m_dwXStyle&eTICK_TEXT||m_dwYStyle&eTICK_TEXT) {
        double dStepX(m_dXMin);
        double dStepY(m_dYMin);
        CTime TTime;
        CString TickText;
        
        /****print the x axis labels****/
        WORD wVertOffset(m_dwXStyle&eAXIS_BOTTOM?(WORD)m_pRect->bottom+pTickRectX->Height()/2+3:(WORD)m_pRect->top-3*pTickRectX->Height()/2-3);

        int nOffset((int)(m_yDepth*sin(D2R(m_dHorzRotation))));
        if (m_dwXStyle&eAXIS_BOTTOM)
            nOffset = 0;

        int nStep(5);
        while (m_dMajorStepXDraw>nStep) {
            nStep += 5;
            }

        if (TYPE_STRIP_CHART&m_dwGenericStyle||
            TYPE_STRIP_CHART_FILLED&m_dwGenericStyle) {
            if (m_bRemoved) {
                //find out where we are supposed to start...
                while (m_dwXStyle&eTICK_TEXT&&dStepX<=m_dXMax+DBL_EPSILON) {
                    if (!((long)dStepX%nStep))
                        break;
                    dStepX += 1;
                    }
                
                //now start printing the labels...
                while (m_dwXStyle&eTICK_TEXT&&dStepX<=m_dXMax+DBL_EPSILON) {
                    if ((long)dStepX%nStep) {
                        dStepX += 1;
                        continue;
                        }
                    _PrintXAxisLabelText(pTickRectX, dStepX, nOffset, wVertOffset, pCallbackFunc, offset);
                    dStepX += nStep;
                    }
                }
            else {
                //print the first label
                pTickRectX->SetRectEmpty();
                _PrintXAxisLabelText(pTickRectX, dStepX, nOffset, wVertOffset, pCallbackFunc, offset);
                
                //find out where we are supposed to start...
                while (m_dwXStyle&eTICK_TEXT&&dStepX<=m_dXMax+DBL_EPSILON) {
                    if (!((long)dStepX%nStep))
                        break;
                    dStepX += 1;
                    }
                
                if ((pTickRectX->right+pTickRectX->Width())>(_XValueToPixel(dStepX)-pTickRectX->Width()/2+nOffset))
                    dStepX += nStep;
                
                //now start printing the labels...
                while (m_dwXStyle&eTICK_TEXT&&((dStepX<=m_dXMax+DBL_EPSILON))) {
                    if ((_XValueToPixel(dStepX)+pTickRectX->Width()-nOffset)<(_XValueToPixel(m_dXMax)-pTickRectX->Width()/2+nOffset))
                        _PrintXAxisLabelText(pTickRectX, dStepX, nOffset, wVertOffset, pCallbackFunc, offset);
                    dStepX += nStep;
                    }
                
                if (m_dXMin+DBL_EPSILON>=m_dXMax) {
                    int dX = (int)(m_yDepth*sin(D2R(m_dHorzRotation)));
                    pTickRectX->SetRectEmpty();
                    TTime = (long)m_dXMax;
                    TickText = TTime.Format(m_sXAxisFormat);
                    m_pDC->DrawText(TickText, pTickRectX, DT_CALCRECT);
                    nOffset = (int)(m_pRect->right-dX-pTickRectX->Width()*1.5);
                    }
                //print the last label
                _PrintXAxisLabelText(pTickRectX, m_dXMax, nOffset, wVertOffset, pCallbackFunc, offset);
                }
            }
        else {
            pTickRectX->SetRectEmpty();
            while (m_dwXStyle&eTICK_TEXT&&dStepX<=m_dXMax) {
                _PrintXAxisLabelText(pTickRectX, dStepX, nOffset, wVertOffset, pCallbackFunc, offset);
                dStepX += m_dMajorStepXDraw;
                }
            }
        /****print the x axis labels****/
        
        /****print the y axis labels****/
        WORD wHorzOffset(m_dwYStyle&eAXIS_LEFT?pTickRectY->Height()/2+3+nYAxisOffset-5:(WORD)m_pRect->right+wMaxWidthYAxis/2-3);

        nOffset = (int)(m_yDepth*sin(D2R(m_dVertRotation)));
        if (m_dwYStyle&eAXIS_LEFT)
            nOffset = 0;

        int nWidth(wMaxWidthYAxis);

        while (m_dwYStyle&eTICK_TEXT&&dStepY<=m_dYMax) {
            pTickRectY->SetRectEmpty();
            TickText.Format(m_sYAxisFormat, dStepY-m_dYOffset);
            m_pDC->DrawText(TickText, pTickRectY, DT_CALCRECT);
            pTickRectY->OffsetRect(wHorzOffset, _YValueToPixel(dStepY)-pTickRectY->Height()/2-nOffset);
            pTickRectY->right = pTickRectY->left + nWidth;
            m_pDC->DrawText(TickText, pTickRectY, DT_RIGHT|DT_VCENTER);
            dStepY += m_dMajorStepYDraw;
            }
        /****print the y axis labels****/
        }
    else if ((m_dwXStyle&eTICK_OUTSIDE)||(m_dwXStyle&eTICK_INSIDE)) {
        //adjust the top/bottom
        if (m_dwXStyle&eAXIS_BOTTOM)
            m_pRect->bottom -= 10;
        else
            m_pRect->top += 10;
        }

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::_PrintAxisText()                                                         */
/*                                                                                              */
/* Purpose : prints the axis text in exists                                                     */
/*                                                                                              */
/* Inputs  : int& nXAxisOffset -> amount of offset due to the x axis text                       */
/*           int& nYAxisOffset -> amount of offset due to the y axis text                       */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 15FEB02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          15FEB02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/        
void C2DScale::_PrintAxisText(int& nXAxisOffset, int& nYAxisOffset) {

    //the y axis text
    CRect Rect;
    if (m_sYAxisText.GetLength()) {
        m_pDC->SelectObject(m_pYAxisFont);
        Rect.SetRectEmpty();
        m_pDC->DrawText(m_sYAxisText, &Rect, DT_CALCRECT);
        
        Rect.bottom ^= Rect.right;
        Rect.right ^= Rect.bottom;
        Rect.bottom ^= Rect.right;
        //compensate for rotated text
        Rect.top -= Rect.Width();

        int nMin(_YValueToPixel(m_dYMin));
        int nMax(_YValueToPixel(m_dYMax));

        Rect.OffsetRect(0, nMax);
        Rect.OffsetRect(0, (m_pRect->Height()-Rect.Height())/2);
        
        nYAxisOffset = 2*Rect.Width();

        if (m_dwYStyle&eAXIS_LEFT) {
            Rect.OffsetRect(7, 0);
            m_pRect->left += Rect.Width()*2 - 7;
            }
        else {
            m_pRect->right -= Rect.Width()*2;
            Rect.OffsetRect(m_FullRect.Width()-Rect.Width()-5, 0);
            }

        m_pDC->DrawText(m_sYAxisText, &Rect, DT_BOTTOM|DT_SINGLELINE);
        m_pDC->SelectObject(m_pFont);
        }
    
    //the x axis text
    if (m_sXAxisText.GetLength()) {
        Rect.SetRectEmpty();
        m_pDC->DrawText(m_sXAxisText, &Rect, DT_CALCRECT);

        int nMin(_XValueToPixel(m_dXMin));
        int nMax(_XValueToPixel(m_dXMax));

        Rect.OffsetRect(nMin, 0);
        Rect.OffsetRect((m_pRect->Width()-Rect.Width())/2, 0);
        
        nXAxisOffset = 2*Rect.Height();

        if (m_dwXStyle&eAXIS_BOTTOM) {
            Rect.OffsetRect(0, m_pRect->Height()-Rect.Height());
            m_pRect->bottom -= Rect.Height()*2;
            }
        else {
            Rect.OffsetRect(0, 10);
            m_pRect->top += Rect.Height()*2;
            }
        
        m_pDC->DrawText(m_sXAxisText, &Rect, DT_RIGHT|DT_VCENTER);
        }
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::_DrawAxis()                                                              */
/*                                                                                              */
/* Purpose : draws the axes                                                                     */
/*                                                                                              */
/* Inputs  : NONE                                                                               */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/* Scott Pelger          06AUG02     add shading to 3D axis, also, fill in the plot area here   */
/*                                                                                              */
/************************************************************************************************/    
void C2DScale::_DrawAxis() {
    
    int dY = (int)(m_yDepth*sin(D2R(m_dVertRotation)));
    int dX = (int)(m_yDepth*sin(D2R(m_dHorzRotation)));

    CRgn Region;
    CBrush Brush(m_ChartFillColor);
    CPoint PointArray[4];
    CPoint PointArray2[4];
    
    if (dY>DBL_EPSILON||m_dwXStyle&eAXIS_BOTTOM) {
        /* the bottom plane
            3-------------------------2
           /                         /
         /                         /
        0-------------------------1
        */
        PointArray[0] = CPoint(m_pRect->left, m_pRect->bottom);
        PointArray[1] = CPoint(m_pRect->right-dX, m_pRect->bottom);
        PointArray[2] = CPoint(m_pRect->right, m_pRect->bottom-dY);
        PointArray[3] = CPoint(m_pRect->left+dX, m_pRect->bottom-dY);
        if (RGB(255, 255, 255)+1!=m_ChartFillColor) {
            Region.CreatePolygonRgn(PointArray, 4, WINDING);
            CBrush Brush(SubdueColor(m_ChartFillColor));
            m_pDC->FillRgn(&Region, &Brush);
            }
        m_pDC->MoveTo(PointArray[0]);
        m_pDC->LineTo(PointArray[1]);
        m_pDC->LineTo(PointArray[2]);
        m_pDC->LineTo(PointArray[3]);

        PointArray2[2] = PointArray[2];
        PointArray2[3] = PointArray[3];
        }
    else {
        m_pDC->MoveTo(m_pRect->left, m_pRect->top);
        m_pDC->LineTo(m_pRect->right, m_pRect->top);
        PointArray2[2] = CPoint(m_pRect->right, m_pRect->bottom);
        PointArray2[3] = CPoint(m_pRect->left, m_pRect->bottom);
        }

    if (dX>DBL_EPSILON||m_dwYStyle&eAXIS_LEFT) {
        /* the right plane
            2
           /|
         /  |
        1   |
        |   |
        |   |
        |   3
        |  / 
        0/
        */
        PointArray[0] = CPoint(m_pRect->left, m_pRect->bottom);
        PointArray[1] = CPoint(m_pRect->left, m_pRect->top+dY);
        PointArray[2] = CPoint(m_pRect->left+dX, m_pRect->top);
        PointArray[3] = CPoint(m_pRect->left+dX, m_pRect->bottom-dY);
        if (RGB(255, 255, 255)+1!=m_ChartFillColor) {
            Region.DeleteObject();
            Region.CreatePolygonRgn(PointArray, 4, WINDING);
            CBrush Brush(SubdueColor(SubdueColor(m_ChartFillColor)));
            m_pDC->FillRgn(&Region, &Brush);
            }
        m_pDC->MoveTo(PointArray[0]);
        m_pDC->LineTo(PointArray[1]);
        m_pDC->LineTo(PointArray[2]);
        m_pDC->LineTo(PointArray[3]);
        
        PointArray2[0] = PointArray[2];
        PointArray2[1] = CPoint(m_pRect->right, m_pRect->top);
        }
    else {
        m_pDC->MoveTo(m_pRect->right, m_pRect->bottom);
        m_pDC->LineTo(m_pRect->right, m_pRect->top);
        PointArray2[0] = CPoint(m_pRect->left, m_pRect->top);
        PointArray2[1] = CPoint(m_pRect->right, m_pRect->top);
        }

    if (RGB(255, 255, 255)+1!=m_ChartFillColor) {
        Region.DeleteObject();
        Region.CreatePolygonRgn(PointArray2, 4, WINDING);
        m_pDC->FillRgn(&Region, &Brush);
        }
    
    Region.DeleteObject();
    Brush.DeleteObject();

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::_DrawGraticules()                                                        */
/*                                                                                              */
/* Purpose : draws the graticules                                                               */
/*                                                                                              */
/* Inputs  : NONE                                                                               */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/    
void C2DScale::_DrawGraticules() {
    
    int dY = (int)(m_yDepth*sin(D2R(m_dVertRotation)));
    int dX = (int)(m_yDepth*sin(D2R(m_dHorzRotation)));
    
    double dStepX(m_dXMin);
    double dStepY(m_dYMin);

    double dInc(0);

    if ((m_dwXStyle&eGRAT_MAJOR)||(m_dwXStyle&eGRAT_MINOR)) {
        if (m_dwXStyle&eGRAT_MINOR)
            dInc = m_dMinorStepX;
        else if (m_dwXStyle&eGRAT_MAJOR)
            dInc = m_dMajorStepXDraw;

        int nStep(5);
        while (m_dMajorStepXDraw>nStep) {
            nStep += 5;
            }

        if (TYPE_STRIP_CHART&m_dwGenericStyle||
            TYPE_STRIP_CHART_FILLED&m_dwGenericStyle) {
            if (m_bRemoved) {
                //find out where we are supposed to start...
                while (m_dwXStyle&eTICK_TEXT&&dStepX<=m_dXMax) {
                    if (!((long)dStepX%nStep))
                        break;
                    dStepX += 1;
                    }
                }
            
            //now start drawing the grats...
            while (m_dwXStyle&eTICK_TEXT&&dStepX<=m_dXMax) {
                if ((long)dStepX%nStep) {
                    dStepX += 1;
                    continue;
                    }
                
                m_pDC->MoveTo(_XValueToPixel(dStepX)+dX, m_pRect->top);
                m_pDC->LineTo(_XValueToPixel(dStepX)+dX, m_pRect->bottom-dY);
                m_pDC->LineTo(_XValueToPixel(dStepX), m_pRect->bottom);
                dStepX += nStep;
                }
            }
        else {
            while (dStepX<=m_dXMax) {
                m_pDC->MoveTo(_XValueToPixel(dStepX)+dX, m_pRect->top);
                m_pDC->LineTo(_XValueToPixel(dStepX)+dX, m_pRect->bottom-dY);
                m_pDC->LineTo(_XValueToPixel(dStepX), m_pRect->bottom);
                dStepX += dInc;
                }
            }

        if (1||dStepX-dInc!=m_dXMax) {
            m_pDC->MoveTo(_XValueToPixel(m_dXMax)+dX, m_pRect->top);
            m_pDC->LineTo(_XValueToPixel(m_dXMax)+dX, m_pRect->bottom-dY);
            }
        }
    
    if ((m_dwYStyle&eGRAT_MAJOR)||(m_dwYStyle&eGRAT_MINOR)) {
        if (m_dwYStyle&eGRAT_MINOR)
            dInc = m_dMinorStepY;
        else if (m_dwYStyle&eGRAT_MAJOR)
            dInc = m_dMajorStepYDraw;

        while (dStepY<=m_dYMax) {
            m_pDC->MoveTo(m_pRect->right, _YValueToPixel(dStepY)-dY);
            m_pDC->LineTo(m_pRect->left+dX, _YValueToPixel(dStepY)-dY);
            m_pDC->LineTo(m_pRect->left, _YValueToPixel(dStepY));
            dStepY += dInc;
            }

        if (m_dwYStyle&eZERO_AXIS&&(m_dYMin-m_dYOffset)<0) {
            m_pDC->MoveTo(m_pRect->right, _YValueToPixel(m_dYOffset)-dY);
            m_pDC->LineTo(m_pRect->left+dX, _YValueToPixel(m_dYOffset)-dY);
            m_pDC->LineTo(m_pRect->left, _YValueToPixel(m_dYOffset));
            }

        if (dStepY-dInc!=m_dYMax) {
            m_pDC->MoveTo(m_pRect->right, _YValueToPixel(m_dYMax)-dY);
            m_pDC->LineTo(m_pRect->left+dX, _YValueToPixel(m_dYMax)-dY);
            }
        }
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::_DrawTickMarks()                                                         */
/*                                                                                              */
/* Purpose : draws tick marks                                                                   */
/*                                                                                              */
/* Inputs  : NONE                                                                               */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/* Scott Pelger          06AUG02     extend the horozonal tick marks one extra pixel to         */
/*                                   compensate for missing vertical axis in strip chart        */
/*                                                                                              */
/************************************************************************************************/    
void C2DScale::_DrawTickMarks() {
    
    double dStepX(m_dXMin);
    double dStepY(m_dYMin);
    int nBottom, nTop;
    int nOffset;

    if ((m_dwXStyle&eTICK_OUTSIDE)||(m_dwXStyle&eTICK_INSIDE)) {
        if (m_dwXStyle&eTICK_OUTSIDE)
            nBottom = m_dwXStyle&eAXIS_BOTTOM?m_pRect->bottom+TICK_LENGTH:m_pRect->top-TICK_LENGTH;
        else
            nBottom = m_dwXStyle&eAXIS_BOTTOM?m_pRect->bottom:m_pRect->top;

        if (m_dwXStyle&eTICK_INSIDE)
            nTop = m_dwXStyle&eAXIS_BOTTOM?m_pRect->bottom-TICK_LENGTH:m_pRect->top+TICK_LENGTH;
        else
            nTop = m_dwXStyle&eAXIS_BOTTOM?m_pRect->bottom:m_pRect->top;

        nOffset = (int)(m_yDepth*sin(D2R(m_dHorzRotation)));
        if (m_dwXStyle&eAXIS_BOTTOM)
            nOffset = 0;

        if (TYPE_STRIP_CHART&m_dwGenericStyle||
            TYPE_STRIP_CHART_FILLED&m_dwGenericStyle) {
            if (m_bRemoved) {
                //find out where we are supposed to start...
                while (m_dwXStyle&eTICK_TEXT&&dStepX<=m_dXMax) {
                    if (!((long)dStepX%5)||(m_dwXStyle&eTICK_MINOR))
                        break;
                    dStepX += 1;
                    }
                }
            
            //now start drawing the grats...
            while (m_dwXStyle&eTICK_TEXT&&dStepX<=m_dXMax) {
                m_pDC->MoveTo(_XValueToPixel(m_dXMin)+nOffset, nBottom);
                m_pDC->LineTo(_XValueToPixel(m_dXMin)+nOffset, nTop);
                if ((long)dStepX%5&&!(m_dwXStyle&eTICK_MINOR)) {
                    dStepX += 1;
                    continue;
                    }
                
                m_pDC->MoveTo(_XValueToPixel(dStepX)+nOffset, nBottom);
                m_pDC->LineTo(_XValueToPixel(dStepX)+nOffset, nTop);
                dStepX += 1;
                }

            m_pDC->MoveTo(_XValueToPixel(m_dXMax)+nOffset, nBottom);
            m_pDC->LineTo(_XValueToPixel(m_dXMax)+nOffset, nTop);
            }
        else {        
            while (dStepX<=m_dXMax) {
                m_pDC->MoveTo(_XValueToPixel(dStepX)+nOffset, nBottom);
                m_pDC->LineTo(_XValueToPixel(dStepX)+nOffset, nTop);
                if (m_dwXStyle&eTICK_MINOR)
                    dStepX += m_dMinorStepX;
                else if (m_dwXStyle&eTICK_MAJOR)
                    dStepX += m_dMajorStepX;
                else
                    break;
                }
            }
        }

    if ((m_dwYStyle&eTICK_OUTSIDE)||(m_dwYStyle&eTICK_INSIDE)) {
        if (m_dwYStyle&eTICK_OUTSIDE)
            nBottom = m_dwYStyle&eAXIS_LEFT?m_pRect->left-TICK_LENGTH:m_pRect->right+TICK_LENGTH;
        else
            nBottom = m_dwYStyle&eAXIS_LEFT?m_pRect->left:m_pRect->right;

        if (m_dwYStyle&eTICK_INSIDE)
            nTop = m_dwYStyle&eAXIS_LEFT?m_pRect->left+TICK_LENGTH:m_pRect->right-TICK_LENGTH;
        else
            nTop = m_dwYStyle&eAXIS_LEFT?m_pRect->left:m_pRect->right;

        nOffset = (int)(m_yDepth*sin(D2R(m_dVertRotation)));
        if (m_dwYStyle&eAXIS_LEFT)
            nOffset = 0;

        while (dStepY<=m_dYMax) {
            m_pDC->MoveTo(nBottom, _YValueToPixel(dStepY)-nOffset);
            m_pDC->LineTo(nTop+1, _YValueToPixel(dStepY)-nOffset);
            if (m_dwYStyle&eTICK_MINOR)
                dStepY += m_dMinorStepY;
            else if (m_dwYStyle&eTICK_MAJOR)
                dStepY += m_dMajorStepY;
            else
                break;
            }
        }

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::_XValueToPixel()                                                         */
/*                                                                                              */
/* Purpose : converts a data point to an X pixel point                                          */
/*                                                                                              */
/* Inputs  : double dValue -> the data point to convert                                         */
/*                                                                                              */
/* Outputs : int <- converted data point                                                        */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
int C2DScale::_XValueToPixel(double dValue) {
    
    double dX = m_yDepth*sin(D2R(m_dHorzRotation));

    double dRes = (m_pRect->Width()-dX)/(m_dXMax-m_dXMin);

    return (int) ((dValue - m_dXMin) * dRes) + m_pRect->left;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::_YValueToPixel()                                                         */
/*                                                                                              */
/* Purpose : converts a data point to a Y pixel point                                           */
/*                                                                                              */
/* Inputs  : double dValue -> the data point to convert                                         */
/*                                                                                              */
/* Outputs : int <- converted data point                                                        */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
int C2DScale::_YValueToPixel(double dValue) {
    
    double dY = m_yDepth*sin(D2R(m_dVertRotation));

    double dRes = (m_pRect->Height()-dY)/(m_dYMin-m_dYMax);

    return (int) (((dValue - m_dYMin) * dRes) + m_pRect->bottom);
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::_XPixelToValue()                                                         */
/*                                                                                              */
/* Purpose : converts an X pixel point to a data point                                          */
/*                                                                                              */
/* Inputs  : double nPixel -> the pixel point to convert                                        */
/*                                                                                              */
/* Outputs : int <- converted pixel point                                                       */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
double C2DScale::_XPixelToValue(int nPixel) {
    
    double dRes = m_pRect->Width()/(m_dXMax-m_dXMin);

    return (nPixel - m_pRect->left) / dRes + m_dXMin;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::_YPixelToValue()                                                         */
/*                                                                                              */
/* Purpose : converts a Y pixel point to a data point                                           */
/*                                                                                              */
/* Inputs  : double nPixel -> the pixel point to convert                                        */
/*                                                                                              */
/* Outputs : int <- converted pixel point                                                       */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
double C2DScale::_YPixelToValue(int nPixel) {
    
    double dRes = m_pRect->Height()/(m_dYMax-m_dYMin);

    return (nPixel - m_pRect->top) / dRes + m_dYMin;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::SetAxisScale()                                                           */
/*                                                                                              */
/* Purpose : sets the scales of a axis based on the first arg                                   */
/*                                                                                              */
/* Inputs  : enum AXIS eAxis -> determines which axis these scales are for                      */
/*           double dMin -> min scale                                                           */
/*           double dMax -> max scale                                                           */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::SetAxisScale(enum AXIS eAxis, double& dMin, double& dMax) {

    if (dMin==dMax) {
        dMin -= DBL_EPSILON;
        dMax += DBL_EPSILON;
        }
    
    switch (eAxis) {
        case X_AXIS :
            m_dXOffset = dMin<0?-dMin:0;
            m_dXMin = dMin + m_dXOffset;
            m_dXMax = dMax + m_dXOffset;
            dMin += m_dXOffset;
            dMax += m_dXOffset;
            break;
        case Y_AXIS :
            m_dPrevYMin = m_dYMin;
            m_dPrevYMax = m_dYMax;
            m_dYOffset = -dMin;
            m_dYMin = dMin + m_dYOffset;
            m_dYMax = dMax + m_dYOffset;
            dMin += m_dYOffset;
            dMax += m_dYOffset;
            break;
        }
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::GetAxisScale()                                                           */
/*                                                                                              */
/* Purpose : sets the scales of a axis based on the first arg                                   */
/*                                                                                              */
/* Inputs  : enum AXIS eAxis -> determines which axis these scales are for                      */
/*           double dMin -> min scale                                                           */
/*           double dMax -> max scale                                                           */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::GetAxisScale(enum AXIS eAxis, double& dMin, double& dMax) {

    switch (eAxis) {
        case X_AXIS :
            dMin = m_dXMin;
            dMax = m_dXMax;
            break;
        case Y_AXIS :
            dMin = m_dYMin;
            dMax = m_dYMax;
            break;
        }
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::SetScaleStep()                                                           */
/*                                                                                              */
/* Purpose : sets the major and minor scale steps of an axis based on the first arg             */
/*                                                                                              */
/* Inputs  : enum AXIS eAxis -> determines which axis these scales are for                      */
/*           double dMin -> min scale                                                           */
/*           double dMax -> max scale                                                           */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::SetScaleStep(enum AXIS eAxis, double dMin, double dMax) {

    switch (eAxis) {
        case X_AXIS :
            m_dMinorStepX = dMin;
            m_dMajorStepX = dMax;
            break;
        case Y_AXIS :
            m_dMinorStepY = dMin;
            m_dMajorStepY = dMax;
            break;
        }
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::GetScaleStep()                                                           */
/*                                                                                              */
/* Purpose : gets the major and minor scale steps of an axis based on the first arg             */
/*                                                                                              */
/* Inputs  : enum AXIS eAxis -> determines which axis these scales are for                      */
/*           double dMin -> min scale                                                           */
/*           double dMax -> max scale                                                           */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 29JAN02     */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          29JAN02     initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::GetScaleStep(enum AXIS eAxis, double& dMin, double& dMax) {

    switch (eAxis) {
        case X_AXIS :
            dMin = m_dMinorStepX;
            dMax = m_dMajorStepX;
            break;
        case Y_AXIS :
            dMin = m_dMinorStepY;
            dMax = m_dMajorStepY;
            break;
        }
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::SetStyle()                                                               */
/*                                                                                              */
/* Purpose : Sets the precision of the specified axis                                           */
/*                                                                                              */
/* Inputs  : BYTE yPrecision -> the precision                                                   */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7FEB02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7FEB02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::SetStyle(DWORD dwStyle) {

    if (X_AXIS&dwStyle)
        m_dwXStyle = dwStyle;

    if (Y_AXIS&dwStyle)
        m_dwYStyle = dwStyle;

    if (GENERIC_STYLE&dwStyle)
        m_dwGenericStyle = dwStyle;

    if (TYPE_STRIP_CHART&m_dwGenericStyle||
        TYPE_STRIP_CHART_FILLED&m_dwGenericStyle)
        m_sXAxisFormat = "%H:%M:%S";
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::ClearStyle()                                                             */
/*                                                                                              */
/* Purpose : Sets the precision of the specified axis                                           */
/*                                                                                              */
/* Inputs  : BYTE yPrecision -> the precision                                                   */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7FEB02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7FEB02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::ClearStyle(DWORD dwStyle) {

    if (X_AXIS&dwStyle)
        m_dwXStyle &= ~dwStyle;

    if (Y_AXIS&dwStyle)
        m_dwYStyle &= ~dwStyle;
    
    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::GetStyle()                                                               */
/*                                                                                              */
/* Purpose : gets the style of the specified axis                                               */
/*                                                                                              */
/* Inputs  : DWORD dwStyle -> the axis to retrieve                                              */
/*                                                                                              */
/* Outputs : DWORD <- the style                                                                 */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7FEB02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7FEB02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
DWORD C2DScale::GetStyle(DWORD dwStyle) {

    switch (dwStyle) {
        case X_AXIS :
            return m_dwXStyle;
            break;
        case Y_AXIS :
            return m_dwYStyle;
            break;
        case GENERIC_STYLE :
            return m_dwGenericStyle;
            break;
        }
    
    return 0;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::SetAxisText()                                                            */
/*                                                                                              */
/* Purpose : sets the text for the specified axis                                               */
/*                                                                                              */
/* Inputs  : enum AXIS eAxis -> the axis whose text is to be set                                */
/*           CString String -> the string to set                                                */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7FEB02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7FEB02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::SetAxisText(enum AXIS eAxis, CString* String) {

    switch (eAxis) {
        case X_AXIS :
            m_sXAxisText = *String;
            break;
        case Y_AXIS :
            m_sYAxisText = *String;
            break;
        }

    return;
    }

/************************************************************************************************/
/*                                                                                              */
/* Function: C2DScale::SetAxisFormatString()                                                    */
/*                                                                                              */
/* Purpose : sets the format string for the specified axis                                      */
/*                                                                                              */
/* Inputs  : enum AXIS eAxis -> the axis whose format string is to be set                       */
/*           CString Format -> the format string                                                */
/*                                                                                              */
/* Outputs : NONE                                                                               */
/*                                                                                              */
/* Author  : Scott Pelger                                             Date Created: 7FEB02      */
/*                                                                                              */
/* Revisions                                                                                    */
/*                                                                                              */
/* Engineer              Date        Description                                                */
/*                                                                                              */
/* Scott Pelger          7FEB02      initial version                                            */
/*                                                                                              */
/************************************************************************************************/
void C2DScale::SetAxisFormatString(enum AXIS eAxis, CString& Format) {

    switch (eAxis) {
        case X_AXIS :
            m_sXAxisFormat = Format;
            break;
        case Y_AXIS :
            m_sYAxisFormat = Format;
            break;
        }

    return;
    }



//***********************************************************************************************
// END OF FILE
// $Log: /Surveyor/GuiLib/2DScale.cpp $
// 
// 1     8/30/02 3:05p Scott.pelger
// initial version
//***********************************************************************************************
