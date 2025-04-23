#pragma once


// CChartDlg-Dialogfeld
#include "ChartCtrl.h"

class CChartDlg : public CDialog
{
	DECLARE_DYNAMIC(CChartDlg)

public:
	/// Typ des Graphen
	/**	Bestimmt das Ausgabeformat der Beschriftung der Y-Achse	*/
	typedef enum MY_CHART_TYPE {
		Umsatz,
		Besucher
	} dt_chart_type;

	/// Konstruktor mit allen nötigen Daten (für Dialog und Export als PNG)
	/** 
		Zur Verwendung der Klasse existieren 2 Möglichkeiten.<br>
		a) Als Dialog -> CChartDlg::DoModal()
		b) Zur Erzeugung einer PNG-Grafik -> ExportToImage()
		Bei Variante b) wird der Dialog nicht angezeigt, sondern nur das Bild erzeugt.

		@param charttype		Einer der Graphtypen aus dt_chart_type
		@param *series			Darzustellende Daten
		@param strWindowTitle	Überschrift des Fensters bzw. der Graphik
		@param labelX = ""		Beschriftung X-Achse
		@param labelY = ""		Beschriftung Y-Achse
	*/
	CChartDlg(dt_chart_type charttype, nsChart::CDataSeries *series, CString strWindowTitle, CString labelX = "", CString labelY = "", CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CChartDlg();

	/// Graph als PNG-Bilddatei speichern ohne den Dialog anzuzeigen
	/** 
		@param *pDoc		Pointer auf CIstoolDoc
		@param filename		Pfad zur Ausgabedatei Endung muss .png sein!
		@param nWidth		Breite der Grafik
		@param nHeight		Höhe der Grafik
	*/
	BOOL ExportToImage(CIstoolDoc* pDoc, CString filename, int nWidth, int nHeight);

// Dialogfelddaten
	enum { IDD = IDD_CHART };

	LRESULT         OnGetPopupText(WPARAM wParam, LPARAM lParam);

protected:

	nsChart::CChartCtrl  m_wndChart;
	nsChart::CDataSeries *m_pSeries;
	CString m_strLabelX;
	CString m_strLabelY;
	CString m_strWindowTitle;

	__time64_t m_tOffset;
	dt_chart_type m_charttype;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedSaveAsBitmap();
};
