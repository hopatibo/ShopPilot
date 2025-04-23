// ChartDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "ChartDlg.h"
#include ".\chartdlg.h"
#include "istooldoc.h"
#include "cximage\ximage.h"
#include "utilimage.h"

using namespace nsChart;
// CChartDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CChartDlg, CDialog)
CChartDlg::CChartDlg(dt_chart_type charttype, CDataSeries* series, CString strWindowTitle, CString labelX, CString labelY, CWnd* pParent /*=NULL*/)
	: CDialog(CChartDlg::IDD, pParent)
{
	m_pSeries = series;
	m_strLabelX = labelX;
	m_strLabelY = labelY;
	m_strWindowTitle = strWindowTitle;
	m_charttype = charttype;
}

CChartDlg::~CChartDlg()
{
}

void CChartDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CChartDlg, CDialog)
	ON_BN_CLICKED(IDC_SAVE_AS_BITMAP, OnBnClickedSaveAsBitmap)
	ON_MESSAGE(WM_GET_POPUP_TEXT, OnGetPopupText)
END_MESSAGE_MAP()





static nsChart::func_callbackfunc myCallbackFunc(double in, __time64_t offset, CString &out) {
	__time64_t diff = (__time64_t)((int)in * 24 *60*60); // Anzahl Tage im Vergleich zu offset

	__time64_t res = offset + diff;

	CTime t(res);
	out = t.Format("%d.%m.");

	return 0;
}
// CChartDlg-Meldungshandler

BOOL CChartDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CTime ti = CTime::GetCurrentTime();

	SetWindowText(m_strWindowTitle);

	//using namespace nsChart;
	CRect Rect;
    GetWindowRect(&Rect); 
    
    int nTop(Rect.top), nLeft(Rect.left);
    
    CWnd* pWnd = GetDlgItem(IDC_CHART);
    pWnd->GetWindowRect(&Rect);
    pWnd->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);

    nTop = Rect.top-nTop - 2*::GetSystemMetrics(SM_CYDLGFRAME) - ::GetSystemMetrics(SM_CYCAPTION);
    nLeft = Rect.left-nLeft;

	m_wndChart.Create(NULL, NULL, WS_CHILD|WS_VISIBLE, CRect(0, 0, 0, 0), this, 1);
    m_wndChart.SetWindowPos(&wndTop, nLeft, nTop, Rect.Width(), Rect.Height(), SWP_SHOWWINDOW);
    
	m_wndChart.SetChartType(TYPE_LINE);
	//m_wndChart.SetChartType(TYPE_XY_CONNECTED);
	//m_wndChart.SetChartType(TYPE_STRIP_CHART);
    m_wndChart.SetLineColor(RGB(150,150,150));
    m_wndChart.SetChartFillColor(RGB(239, 239, 239));
    m_wndChart.SetWindowColor(RGB(255, 255, 255));
    m_wndChart.SetStyle((STYLES)(m_wndChart.GetStyle()|RAISED_BORDER));

    m_wndChart.SetAxisStyleX(eTICK_MINOR | m_wndChart.GetAxisStyleX());
    m_wndChart.SetAxisStyleY(eAUTO_SCALE|m_wndChart.GetAxisStyleY());

	m_wndChart.SetAxisScale(X_AXIS, 0., m_pSeries->GetCount()-1);
	m_wndChart.SetScaleStep(X_AXIS, 1., 1.);
	
	//m_wndChart.SetAxisText(X_AXIS, new CString("hello world"));
	if (m_strLabelX != "") { m_wndChart.SetAxisText(X_AXIS, &m_strLabelX); }
	if (m_strLabelY != "") { m_wndChart.SetAxisText(Y_AXIS, &m_strLabelY); }

    //m_wndChart.SetAxisFormatString(X_AXIS, CString("%.02f"));
    
	if (m_charttype == MY_CHART_TYPE::Besucher) {
		m_wndChart.SetAxisFormatString(Y_AXIS, CString("%d"));
	} else {
		m_wndChart.SetAxisFormatString(Y_AXIS, CString("%.02f"));
	}

    m_wndChart.Purge();
    m_wndChart.AddDataSeries("Series 1", RGB(255, 0, 0));
    /*m_wndChart.AddDataSeries("Series 2", RGB(0, 255, 0));
    m_wndChart.AddDataSeries("Series 3", RGB(0, 0, 255));*/

	for (int i = 0; i < m_pSeries->GetCount(); i++) {
		CDataPoint* p = m_pSeries->GetAt(i);
		m_wndChart.AddDataPoint(p);

		if (!i) {
			m_wndChart.SetCallback(myCallbackFunc, (__time64_t)p->m_dX);
			m_tOffset = (__time64_t)p->m_dX;
		}
	}

    m_wndChart.SetHeaderTextColor(0);
    m_wndChart.SetFooterTextColor(0);
    m_wndChart.ShowHeader(FALSE);
    m_wndChart.ShowFooter(FALSE);
    m_wndChart.SetLegendPosition(eBOTTOM);
    m_wndChart.SetLegendAutoHide(50, 80);
    
    m_wndChart.Invalidate();
    m_wndChart.UpdateWindow();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

BOOL CChartDlg::ExportToImage(CIstoolDoc* pDoc, CString filename, int nWidth, int nHeight) {
	CTime ti = CTime::GetCurrentTime();

	//SetWindowText(m_strWindowTitle);
	nsChart::CChartCtrl m_wndChart;
	//using namespace nsChart;
	CRect Rect(0,0, nWidth, nHeight);
	
	int nTop(Rect.top), nLeft(Rect.left);
	
	nTop = Rect.top-nTop - 2*::GetSystemMetrics(SM_CYDLGFRAME) - ::GetSystemMetrics(SM_CYCAPTION);
	nLeft = Rect.left-nLeft;

	//m_wndChart.Create(NULL, NULL, WS_CHILD|WS_VISIBLE, CRect(0, 0, 0, 0), pDoc->m_pTabView, 1);
	//m_wndChart.SetWindowPos((CWnd*)HWND_NOTOPMOST, nLeft, nTop, Rect.Width(), Rect.Height(), SWP_SHOWWINDOW);

	m_wndChart.Create(NULL, NULL, WS_CHILD, Rect, (CWnd*)pDoc->m_pTabView, 1);
	
	m_wndChart.SetChartType(TYPE_LINE);
	//m_wndChart.SetChartType(TYPE_XY_CONNECTED);
	//m_wndChart.SetChartType(TYPE_STRIP_CHART);
	m_wndChart.SetLineColor(RGB(150,150,150));
	m_wndChart.SetChartFillColor(RGB(239, 239, 239));
	m_wndChart.SetWindowColor(RGB(255, 255, 255));
	m_wndChart.SetStyle((STYLES)(m_wndChart.GetStyle()|RAISED_BORDER));

	m_wndChart.SetAxisStyleX(eTICK_MINOR | m_wndChart.GetAxisStyleX());
	m_wndChart.SetAxisStyleY(eAUTO_SCALE|m_wndChart.GetAxisStyleY());

	m_wndChart.SetAxisScale(X_AXIS, 0., m_pSeries->GetCount()-1);
	m_wndChart.SetScaleStep(X_AXIS, 1., 1.);

	//m_wndChart.SetAxisText(X_AXIS, new CString("hello world"));
	if (m_strLabelX != "") { m_wndChart.SetAxisText(X_AXIS, &m_strLabelX); }
	if (m_strLabelY != "") { m_wndChart.SetAxisText(Y_AXIS, &m_strLabelY); }

	//m_wndChart.SetAxisFormatString(X_AXIS, CString("%.02f"));
	
	if (m_charttype == MY_CHART_TYPE::Besucher) {
		m_wndChart.SetAxisFormatString(Y_AXIS, CString("%7.f"));
	} else {
		m_wndChart.SetAxisFormatString(Y_AXIS, CString("%7.02f"));
	}

	m_wndChart.Purge();
	m_wndChart.AddDataSeries("Series 1", RGB(255, 0, 0));
	/*m_wndChart.AddDataSeries("Series 2", RGB(0, 255, 0));
	m_wndChart.AddDataSeries("Series 3", RGB(0, 0, 255));*/

	for (int i = 0; i < m_pSeries->GetCount(); i++) {
		CDataPoint* p = m_pSeries->GetAt(i);
		m_wndChart.AddDataPoint(p);

		if (!i) {
			m_wndChart.SetCallback(myCallbackFunc, (__time64_t)p->m_dX);
		}
	}

	m_wndChart.SetHeaderTextColor(0);
	m_wndChart.SetFooterTextColor(0);
	m_wndChart.ShowHeader(TRUE);
	m_wndChart.ShowFooter(FALSE);
	//m_wndChart.ShowLegend(TRUE);
	//m_wndChart.ShowSeriesLegend();
	//m_wndChart.ShowPointLegend();
	m_wndChart.SetLegendPosition(eBOTTOM);
	m_wndChart.SetLegendAutoHide(50, 80);
	
	m_wndChart.Invalidate();
	m_wndChart.UpdateWindow();

	//m_wndChart.SetHeaderText(eLEFT, CString("Left Header Text"));
	m_wndChart.SetHeaderText(eMIDDLE, m_strWindowTitle);
	//m_wndChart.SetHeaderText(eRIGHT, CString("Right Header Text"));
	
	//m_wndChart.SetFooterText(eLEFT, CString("Left Footer Text"));
	//m_wndChart.SetFooterText(eMIDDLE, CString("Mid Footer Text"));
	//m_wndChart.SetFooterText(eRIGHT, CString("Right Footer Text"));
	
	// Bild erzeugen
	CString pngFile = filename;
	CString bmpFile = filename + ".bmp";

	// Verzeichnis vorhanden? Falls nicht: anlegen
	{
		int p = filename.ReverseFind('\\');
		CString dir = filename.Left(p);
		CreateDirectory(dir, NULL);
	}

	if (m_wndChart.ExportBMPToFile(&bmpFile)) return FALSE;
	nsCxImage::CxImage p(bmpFile, nsCxImage::CXIMAGE_FORMAT_BMP);
	if (!p.Save(pngFile, nsCxImage::CXIMAGE_FORMAT_PNG)) return FALSE;

	DeleteFile(bmpFile);

	return TRUE;

}

void CChartDlg::OnBnClickedSaveAsBitmap()
{
	CFileDialog Dlg(FALSE, "bmp", "Unbenannt", OFN_HIDEREADONLY|OFN_OVERWRITEPROMPT, "Bitmap Files (*.bmp)|*.bmp||");

    Dlg.m_ofn.lpstrTitle = "Diagramm als Bitmap speichern...";

	if (IDOK==Dlg.DoModal()) {
		m_wndChart.ExportBMPToFile(&Dlg.GetPathName());
		return;
    }
}

LRESULT CChartDlg::OnGetPopupText(WPARAM wParam, LPARAM lParam) {

    CDataPoint* pDataPoint = (CDataPoint*)wParam;
    CString* MessageText = (CString*)lParam;

	//__time64_t diff = (__time64_t)((int)in * 24 *60*60); // Anzahl Tage im Vergleich zu offset
	//__time64_t res = offset + diff;

	CTime t((__time64_t)pDataPoint->m_dX);
	CString tmp = t.Format("%d.%m.%y");

	if (m_charttype == MY_CHART_TYPE::Besucher) {
		MessageText->Format("Besucher am %s: %d Besucher", tmp, (int)pDataPoint->m_dY);
	} else if (m_charttype == MY_CHART_TYPE::Umsatz) {
		MessageText->Format("Umsatz am %s: %.02f €", tmp, pDataPoint->m_dY);
	}
    return 0;
}
