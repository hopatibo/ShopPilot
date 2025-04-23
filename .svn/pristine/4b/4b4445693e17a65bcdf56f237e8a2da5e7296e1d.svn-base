/************************************************************************************************
// $Header: /Surveyor/GuiLib/2DScale.h 1     8/30/02 3:05p Scott.pelger $
//***********************************************************************************************
/************************************************************************************************/
/*                                                                                              */
/* File    : 2DScale.h                                                                          */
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
#if !defined(AFX_2DSCALE_H__4C11AF0A_7C23_4F26_9717_0D149B930D12__INCLUDED_)
#define AFX_2DSCALE_H__4C11AF0A_7C23_4F26_9717_0D149B930D12__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ChartConstants.h"
#include "math.h"
#include "DataSeries.h"
#include "MemDC.h"

namespace nsChart {

typedef int				(*func_callbackfunc)(double in, __time64_t offset, CString &out);

class AFX_EXT_CLASS C2DScale {

    public:

	    C2DScale(BOOL bXAxis=TRUE, BOOL bYAxis=TRUE);
	    virtual     ~C2DScale();

        COLORREF    GetLineColor(void) {return m_LineColor;};
        void        SetLineColor(COLORREF LineColor);
        COLORREF    GetChartFillColor(void) {return m_ChartFillColor;};
        void        SetChartFillColor(COLORREF FillColor) {m_ChartFillColor = FillColor;};
        void        DrawAxis(nsChart::CMemDCChart* pDC, CRect* pRect, void *pCallbackFunc, __time64_t offset);
        void        SetStyle(DWORD dwStyle);
        void        ClearStyle(DWORD dwStyle);
        DWORD       GetStyle(DWORD dwStyle);
        
        void        SetAxisScale(enum AXIS eAxis, double& dMin, double& dMax);
        void        GetAxisScale(enum AXIS eAxis, double& dMin, double& dMax);
        void        SetScaleStep(enum AXIS eAxis, double dMin, double dMax);
        void        GetScaleStep(enum AXIS eAxis, double& dMin, double& dMax);
        
        void        SetAxisFormatString(enum AXIS eAxis, CString& Format);
        
        BYTE        GetDepth(void) {return m_yDepth;};
        double      GetHorzRotation(void) {return m_dHorzRotation;};
        double      GetVertRotation(void) {return m_dVertRotation;};
        void        SetDepth(BYTE yDepth) {m_yDepth = yDepth;};
        void        SetHorzRotation(double dHorzRotation) {m_dHorzRotation = dHorzRotation;};
        void        SetVertRotation(double dVertRotation) {m_dVertRotation = dVertRotation;};
        void        SetAxisText(enum AXIS eAxis, CString* String);
        void        NotifyRemovedDataPoint(BOOL bRemoved) {m_bRemoved = bRemoved;};
        
        CFont*      m_pYAxisFont;
        CFont*      m_pFont;
        CString     m_sXAxisText;
        CString     m_sYAxisText;
        CString     m_sXAxisFormat;
        CString     m_sYAxisFormat;

        friend void CDataSeriesArray::DrawData(nsChart::CMemDCChart* pDC, C2DScale* pScale);
        friend void CDataSeriesArray::DrawIcons(nsChart::CMemDCChart* pDC, C2DScale* pScale);
        friend void CDataSeriesArray::_DrawLineChart(int nX, int nY);
        friend void CDataSeriesArray::_DrawRotatedLineChart(int nX, int nY);
        friend void CDataSeriesArray::_DrawAreaChart(int nX, int nY);
        friend void CDataSeriesArray::_DrawXYChart(int nX, int nY);
        friend void CDataSeriesArray::_DrawRotatedXYChart(int nX, int nY);
        friend void CDataSeriesArray::_DrawBarChart(int nX, int nY);
        friend void CDataSeriesArray::_DrawPieChart(int nX, int nY);
        friend void CDataSeriesArray::_DrawRotatedPieChart(int nX, int nY);
        
        CRect*      GetRect(void) {return m_pRect;};
        BOOL        HasVerticalScalingChanged(void) {return m_dPrevYMin!=m_dYMin||m_dPrevYMax!=m_dYMax;};
        
        double      GetAxisOffset(enum AXIS eAxis) {return eAxis==X_AXIS?m_dXOffset:m_dYOffset;};
        
    private:
        void        _SetDrawingArea(WORD& wMaxWidthXAxis, WORD& wMaxWidthYAxis, int& nXAxisOffset, int& nYAxisOffset, CRect* TickRectX, CRect* TickRectY, void* pCallbackFunc, __time64_t offset);
        void        _DrawTickText(WORD wMaxWidthXAxis, WORD wMaxWidthYAxis, int nXAxisOffset, int nYAxisOffset, CRect* TickRectX, CRect* TickRectY, void* pCallbackFunc, __time64_t offset);
        void        _PrintXAxisLabelText(CRect* pTickRectX, double dStepX, int nOffset, WORD wVertOffset, void* pCallbackFunc, __time64_t offset);
        void        _PrintAxisText(int& nXAxisOffset, int& nYAxisOffset);
        void        _DrawAxis(void);
        void        _DrawGraticules(void);
        void        _DrawTickMarks(void);
        int         _XValueToPixel(double dValue);
        int         _YValueToPixel(double dValue);
        double      _XPixelToValue(int nPixel);
        double      _YPixelToValue(int nPixel);

    private:
        BOOL        m_bXAxis;
        BOOL        m_bYAxis;
        double      m_dXMin;
        double      m_dXMax;
        double      m_dYMin;
        double      m_dYMax;
        double      m_dPrevYMin; //means of detecting a vertical scaling delta
        double      m_dPrevYMax; //means of detecting a vertical scaling delta
        
        //the following are for negative values, when this class was
        //implemented negative data points were not taken into consideration
        //it is easier of provide an offset than to make all code work
        //for both negative and positive data points
        double      m_dXOffset; //offset for negative data values
        double      m_dYOffset; //offset for negative data values
        
    protected:
        double      m_dMinorStepX;
        double      m_dMajorStepX;
        double      m_dMajorStepXDraw;
        double      m_dMinorStepY;
        double      m_dMajorStepY;
        double      m_dMajorStepYDraw;
        DWORD       m_dwXStyle;
        DWORD       m_dwYStyle;
        DWORD       m_dwGenericStyle;

        nsChart::CMemDCChart*     m_pDC;
        CPen        m_Pen;
        CRect*      m_pRect;
        CRect       m_FullRect;
        
        COLORREF    m_LineColor;
        COLORREF    m_ChartFillColor;
        
        BYTE        m_yDepth;
        double      m_dHorzRotation;
        double      m_dVertRotation;

        BOOL        m_bRemoved; //for the strip chart
    };
}
#endif // !defined(AFX_2DSCALE_H__4C11AF0A_7C23_4F26_9717_0D149B930D12__INCLUDED_)


//***********************************************************************************************
// END OF FILE
// $Log: /Surveyor/GuiLib/2DScale.h $
// 
// 1     8/30/02 3:05p Scott.pelger
// initial version
//***********************************************************************************************
