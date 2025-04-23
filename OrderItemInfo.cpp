// OrderItemInfo.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "catobj.h"
#include "statobj.h"
#include "catattrib.h"
#include "util.h"
#include "IstoolDoc.h"
#include "OrderItemInfo.h"
#include "pilotini.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderItemInfo 

IMPLEMENT_DYNCREATE(COrderItemInfo, CEditView) 

COrderItemInfo::COrderItemInfo()
	: CEditView()
{
	m_blz = _T("");
	m_email = _T("");
	m_fax = _T("");
	m_firma = _T("");
	m_konto = _T("");
	m_land = _T("");
	m_name = _T("");
	m_ort = _T("");
	m_plz = _T("");
	m_strasse = _T("");
	m_telefon = _T("");
	m_vorname = _T("");
	m_zahlungsweise = _T("");
	m_anrede = _T("");
	m_info = _T("");
	m_bestelldaten = _T("");
	m_kundennr = _T("");
	m_haendlerid = _T("");
	m_subkatalogid = _T("");
	m_pDoc = NULL;
	m_pOldDoc = m_pDocument;
	//{{AFX_DATA_INIT(COrderItemInfo)
	
	//}}AFX_DATA_INIT

}


COrderItemInfo::~COrderItemInfo() {
	m_pDocument = m_pOldDoc;
};


void COrderItemInfo::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COrderItemInfo)
	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COrderItemInfo, CEditView)
	//{{AFX_MSG_MAP(COrderItemInfo)
	ON_WM_SIZE()
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT_PREVIEW,OnUpdateFilePrintPreview)
	ON_UPDATE_COMMAND_UI(ID_FILE_PRINT,OnUpdateFilePrint)
	ON_COMMAND(ID_FILE_PRINT,ExFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW,ExFilePrintPreview)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderItemInfo 
CIstoolDoc* COrderItemInfo::GetDocument()
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIstoolDoc)));
	return (CIstoolDoc*)m_pDocument;
}


void COrderItemInfo::OnSize(UINT nType, int cx, int cy) 
{
	CEditView::OnSize(nType, cx, cy);
	CString ss;
	ss.Format("%d",cy);
	Cpilotini::WriteSPilotProfileString("windowpos","auftrsplitv_y2",ss);
}

void COrderItemInfo::UpdateFormData(COrderItem *oi) {

	m_anrede=oi->anrede;
	m_info=oi->rtime.Format("%a, %b %d, %y %X   +++  ") + oi->zusatz + " +++ " + oi->browser +"  +++  " + oi->client;
	m_blz=oi->BLZ;
	m_email=oi->email;
	m_fax=oi->fax;
	m_firma=oi->firma;
	m_konto=oi->konto;
	m_land=oi->LKZ;
	m_name=oi->name;
	m_ort=oi->ort;
	m_plz=oi->PLZ;
	m_strasse=oi->strasse;
	m_telefon=oi->tel;
	m_vorname=oi->vorname;
	m_zahlungsweise=oi->zahlung;
	
	m_PrintStrings.RemoveAll();

	m_PrintStrings.AddTail("Benachrichtigung: " + oi->GetDatabyName(DN_NOTI_TYPE) + "\r\n");

	m_PrintStrings.AddTail(oi->firma);
	m_PrintStrings.AddTail(oi->anrede + " " + oi->vorname + " " + oi->name);
	m_PrintStrings.AddTail(oi->LKZ + " " + oi->PLZ + " " + oi->ort);
	m_PrintStrings.AddTail(oi->strasse);
	m_PrintStrings.AddTail(oi->email + " (tel) " + oi->tel +  " (fax) " + oi->fax);
	m_PrintStrings.AddTail(oi->zahlung + " " + oi->BLZ + " " + oi->konto);	
	m_PrintStrings.AddTail("Kundennr.: "+oi->kundennr + " HändlerID: "+oi->haendlerid + " SubkatalogID: "+oi->subkatalogid);
	
	m_PrintStrings.AddTail("-------------------------------------------------");
 	CString produkt;
	POSITION k = oi->mylist.GetHeadPosition();
	while (k) {
 		COrderList* ol = oi->mylist.GetAt(k);
		CString Descr = SearchItemDesc(ol->baseid);
		double price;
		CString mark;
		if (ol->customprice.GetLength()) {
			price =  atof(CUtil::LocaleNumber(ol->customprice));
			mark = "*";
		} else {
			price =  atof(CUtil::LocaleNumber(ol->price));
			mark = " ";
		}
		produkt.Format("%-12s %4s %8.2f %1s %-30s",
				ol->productid,
				ol->count,
				price,
				mark,
				Descr);
		m_bestelldaten += produkt;
		m_PrintStrings.AddTail(produkt);	
		if (ol->custom1text.GetLength()) {
			m_PrintStrings.AddTail(ol->custom1text);
			m_bestelldaten += ol->custom1text;
		}
		if (ol->custom2text.GetLength()) {
			m_PrintStrings.AddTail(ol->custom2text);
			m_bestelldaten += ol->custom2text;
		}
		if (ol->custom3text.GetLength()) {
			m_PrintStrings.AddTail(ol->custom3text);
			m_bestelldaten += ol->custom3text;
		}
		oi->mylist.GetNext(k);
	}
	m_PrintStrings.AddTail("-------------------------------------------------");
	//benutzerdefinierte Felder
	POSITION p = oi->extra_attrib_data_user.GetHeadPosition();
	while(p) {
		CCatAttribData* ad = oi->extra_attrib_data_user.GetAt(p);
		m_PrintStrings.AddTail(ad->np->name +": " + ad->GetValue());
		oi->extra_attrib_data_user.GetNext(p);
	}


	UpdateData(FALSE);

	m_PrintStrings.AddTail("Bestelldatum: " + oi->rtime.Format("%a, %b %d, %y %X") +
		"\r\n" + "Browser: " + oi->browser  + "\r\nClient-IP: " + oi->client);

	m_PrintStrings.AddTail(""); //Leerzeile


	int pos = 0;
	CString token;
	token = CUtil::GetToken(oi->zusatz,"||",pos);
	token = token.Right(token.GetLength() - 1);

	m_FormStrings.RemoveAll();

	while(pos > 0) {
			m_FormStrings.AddTail(token); 
			token = CUtil::GetToken(oi->zusatz,"||",pos);
	}
	m_FormStrings.AddTail(token);
	// letztes "|" entfernen
	token = m_FormStrings.GetTail();
	token = token.Left(token.GetLength() - 1);
	m_FormStrings.RemoveTail();
	m_FormStrings.AddTail(token); 

	SortStringList(&m_FormStrings);
	m_PrintStrings.AddTail(&m_FormStrings);

	UpdateEditView();	
	UpdateData(FALSE);
};


CString COrderItemInfo::SearchItemDesc(CString it_string)
{
	int i =0;
	CString item = it_string;
//	item=CUtil::GetToken(it_string,":",i); //Zusatzeigenschaften ausfiltern
	m_pDoc = GetDocument();
	ASSERT(m_pDoc);

	POSITION p = (m_pDoc->myitems).GetHeadPosition();
	CItem* it;
	while (p) {
		it = (CItem*) (m_pDoc->myitems).GetAt(p);
		if (it->GetIdNr() == item)
			return it->GetDescription();
		(m_pDoc->myitems).GetNext(p);
	}
	CSubItem* sit;
	p = (m_pDoc->mysubitems).GetHeadPosition();
	while (p) {
		sit = (CSubItem*) (m_pDoc->mysubitems).GetAt(p);
		if (sit->GetIdNr() == item)
			return sit->GetDescription();
		(m_pDoc->mysubitems).GetNext(p);
	}
	return "";
}


void COrderItemInfo::ExFilePrint() 
{
	CView::OnFilePrint();
}


void COrderItemInfo::ExFilePrintPreview() 
{
	CView::OnFilePrintPreview();
}

// Berechnung der Druckausgabe (Anzahl Strings, usw.)
void COrderItemInfo::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
 	
 	CRect strRect(0,0,0,0);
	CFont m_BodyFont, m_HeadingFont;
 
	nPrintPos = NULL;
 	//endeflag = FALSE;

 	pDC->SetMapMode(MM_TEXT);

	// Umrechnungskonstanten
	double PixelProMm_H =  pDC->GetDeviceCaps(LOGPIXELSX) / (25.4);
 	double PixelProMm_V =  pDC->GetDeviceCaps(LOGPIXELSY) / (25.4);
 	double SeiteMm_V =     pDC->GetDeviceCaps(VERTSIZE);
 
	// Randbreiten in Pixel
 	int LinkerRand = (int) (10.0 * PixelProMm_H);
 	int ObererRand = (int) (10.0 * PixelProMm_V);
	
	// Seitenhöhe in Pixel
	int ysize = (int) (pDC->GetDeviceCaps(VERTSIZE) * PixelProMm_V);

	// Schrift für Überschrift
 	LOGFONT lf;
 	memset(&lf,0,sizeof LOGFONT);
 	int PointSize = 10;
 	lf.lfHeight = -MulDiv(PointSize-2, pDC->GetDeviceCaps(LOGPIXELSY), 72);
 	lf.lfWeight = FW_NORMAL;	   
 	strcpy_s(lf.lfFaceName,"Courier New");	
 	m_HeadingFont.CreateFontIndirect(&lf);
	
	// Normale Schrift
	// Muss hier und in OnPrint nochmals erzeugt werden (Unterschiedliche
	//													 Schrifthöhen)
	//                          10 Pkt. 
 	m_BodyFont.CreatePointFont(100, "Courier New", pDC);

	// Schrift auswählen
	pDC->SelectObject(&m_BodyFont); 

	int iY = ObererRand;
	BOOL startnewpage = TRUE;
	int pcount = 1;
	int linecount = 0;
	printpage* ppage = NULL;

	POSITION p = m_PrintStrings.GetHeadPosition();
	while(p) {

		strRect.left  = LinkerRand;
 		strRect.right = (long) PixelProMm_H *(pDC->GetDeviceCaps(HORZSIZE) - 10);

		// Neue Seite anlegen
		if (startnewpage) {
			ppage = new printpage;
			ppage->pagenr=pcount;
			startnewpage = FALSE;
			printpage_list.AddTail(ppage);

		}
		CString str = m_PrintStrings.GetAt(p);
		// Behandlung von Multline Strings (z.B. PayPalInfo) 
		if (str.Find('\n')) {
			POSITION save = p;
			POSITION first = NULL;
			int i = 0;
			while(i >= 0) {
				CString line =	str.Tokenize("\n",i);
				p = m_PrintStrings.InsertAfter(p,line);
				if (!first) {
					first = p;
				}
			}
			m_PrintStrings.RemoveAt(save); // urspruenlichen String loeschen
			str = m_PrintStrings.GetAt(first);
			p = first;
		}
		ppage->lines.AddTail(str);

		strRect.top = iY;
		// Höhe der Ausgabe berechnen (Pixel)
		int n = pDC->DrawText( str, &strRect, DT_CALCRECT | DT_EXPANDTABS | DT_WORDBREAK | DT_NOCLIP  );

		// Ausgabebereich verschieben
		iY += n;

		// Seitenende erreicht ?
		if (iY < ysize ) {
			++linecount;
		}
		else {
			startnewpage = TRUE;
			linecount = 0;
			++pcount;
			iY = ObererRand;
		}
		m_PrintStrings.GetNext(p);
	}
	pInfo->SetMaxPage(pcount);
	m_BodyFont.DeleteObject();
}

void COrderItemInfo::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
 	POSITION p = printpage_list.GetHeadPosition();
	while(p) {
		printpage *pp = (printpage*) printpage_list.GetAt(p);
		printpage_list.GetNext(p);
		delete pp;
	}
	printpage_list.RemoveAll();
}

// Ausgabe der Strings
void COrderItemInfo::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{
 	CRect strRect(0,0,0,0);
	CFont m_BodyFont, m_HeadingFont;

 	pDC->SetMapMode(MM_TEXT); // Sets the mapping mode
	
	// Umrechnungskonstanten
	double PixelProMm_H =  pDC->GetDeviceCaps(LOGPIXELSX) / (25.4);
 	double PixelProMm_V =  pDC->GetDeviceCaps(LOGPIXELSY) / (25.4);
 	double SeiteMm_V =     pDC->GetDeviceCaps(VERTSIZE);
 
 	int LinkerRand = (int) (10.0 * PixelProMm_H);
 	int ObererRand = (int) (10.0 * PixelProMm_V);

	// Seitenhöhe
	int ysize = (int) (pDC->GetDeviceCaps(VERTRES));

	// Schrift für Drucker nochmals erzeugen (sonst Höhendifferenz!)
	m_BodyFont.CreatePointFont(100, "Courier New",pDC);
 	
	// Oben positionieren
 	int iY = ObererRand;
	int nCurPage = (pInfo->m_nCurPage);
	POSITION p = printpage_list.GetHeadPosition();
	while(p) {
		
		// Ausgabebereich berechnen
		strRect.left  = LinkerRand;
 		strRect.right = (long) PixelProMm_H *(pDC->GetDeviceCaps(HORZSIZE) - 10);
		
		// Seiten holen
		printpage *pp = (printpage*) printpage_list.GetAt(p);
		printpage_list.GetNext(p);

		if (pp->pagenr == nCurPage) {
			// Überschrift
 			pDC->SelectObject(&m_HeadingFont);	
 			PrintPageHeader(pDC,pInfo);
			POSITION lp = pp->lines.GetHeadPosition();
 			
			// Normale Schrift benutzen
 			pDC->SelectObject(&m_BodyFont); 
 			while (lp) {
 				CString str = pp->lines.GetAt(lp);
				pp->lines.GetNext(lp);
				strRect.top = iY;
				strRect.bottom = iY + 10;
				iY += pDC->DrawText( str, &strRect, DT_EXPANDTABS | DT_WORDBREAK | DT_NOCLIP );
 			}
		}
 	}
	m_BodyFont.DeleteObject();
}

void COrderItemInfo::PrintPageHeader(CDC *pDC, CPrintInfo* pInfo)
{
 	CTime now = CTime::GetCurrentTime();
 	CString m_strApplName = ((CString) AfxGetAppName()  + " - " 
 		+  GetDocument()->GetTitle() + " - " + now.Format("%a, %b %d, %y %X") );
 	CPoint point(0,0);
 
 	// Print Product Name
 	pDC->TextOut(point.x, point.y, m_strApplName);
 
 	CString strTemp;
 	strTemp.Format("Seite %d",pInfo->m_nCurPage);
 
 	// Place the page number as far as possible at the right side of the paper.
 	int Right = pInfo->m_rectDraw.right;
 	CSize size = pDC->GetTextExtent(strTemp);
 	point.x += Right-size.cx;
 
 	// Print page Number
 	pDC->TextOut(point.x, point.y, strTemp);
 
 	CRect rcCalcText(0,0,0,0);
 	pDC->DrawText(strTemp, rcCalcText, DT_CALCRECT);
 	int nStringheight = rcCalcText.bottom;
 	pDC->MoveTo(0 ,nStringheight);
 	pDC->LineTo(Right,nStringheight);
} 


void COrderItemInfo::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo) 
{
	if ( !pDC->IsPrinting() )
		CView::OnPrepareDC(pDC, pInfo);
	else {
	/*	if ((endeflag) && (pInfo != NULL)) {
			pInfo->m_bContinuePrinting = FALSE;
			endeflag = FALSE;
 		}*/
 	}
}

BOOL COrderItemInfo::OnPreparePrinting(CPrintInfo* pInfo)
{
 	// default preparation
 	return DoPreparePrinting(pInfo);
}

void COrderItemInfo::OnUpdateFilePrintPreview(CCmdUI* pCmdUI) {
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void COrderItemInfo::OnUpdateFilePrint(CCmdUI* pCmdUI)  {
	pCmdUI->Enable(true && HAS_ACCESS_TO_CMD(pCmdUI->m_nID));
}

void COrderItemInfo::WriteText(LPCSTR lpszString)
{
	CEdit& Edit = GetEditCtrl();
	Edit.SetSel(-1, -1, NULL);
	Edit.ReplaceSel(lpszString);
}

void COrderItemInfo::OnInitialUpdate() 
{
	m_font = new CFont;
	LOGFONT lf;
	memset(&lf, 0, sizeof(LOGFONT));       // zero out structure
	lf.lfHeight = 14;                      // request a 12-pixel-height font
	strcpy_s(lf.lfFaceName, "Courier New");  // request a face name "Arial"
	VERIFY(m_font->CreateFontIndirect(&lf));  // create the font
	SetFont(m_font, FALSE);

	ClearView();
	GetEditCtrl().SetReadOnly(TRUE);
	GetEditCtrl().SetMargins(20,20);
	CEditView::OnInitialUpdate();
}

void COrderItemInfo::ClearView()
{
	// Löschen aller Zeilen
	GetEditCtrl().SetWindowText(NULL);
}

void COrderItemInfo::UpdateEditView()
{
	POSITION pos;
	CString str;
	CStringList list;

	ClearView();

	// Ausgabe der Bestellung im EditView
	pos = m_PrintStrings.GetHeadPosition();
	while (pos) {
		str += m_PrintStrings.GetAt(pos) + "\r\n";
		m_PrintStrings.GetNext(pos);
	}
	WriteText(str);
	GetEditCtrl().SetSel(1, 1, NULL);
}

void COrderItemInfo::SetDocument(CIstoolDoc* pdoc) {
	m_pDocument = pdoc;
}

void COrderItemInfo::SortStringList(CStringList *list) {

	POSITION pos = list->GetHeadPosition();

	// Temporary CString list
	CString* string = new CString[list->GetCount()];

	// Put the buffer pointers in an array
	char** ptrArray = new char*[list->GetCount()];
	for(int j = 0; j < list->GetCount();j++)
	{
		string[j] = list->GetNext(pos);
		ptrArray[j] = string[j].GetBuffer(256);
	}

	qsort(ptrArray, list->GetCount(), sizeof(char*),Compare_for_Sorting);

   // Empty the list and put back the sorted values
	int count = list->GetCount();
	list->RemoveAll();

	for(int j = 0; j < count;j++)
	{
		list->AddTail((char*) ptrArray[j]);
	}
}

int  COrderItemInfo::Compare_for_Sorting(const void *a ,const void *b) {
	char *aa = *(char**) a;
	char *bb = *(char**) b;

//	int result = strcmp((char*) a,(char*) b);
	int result = strcmp(*(char **)a, *(char **)b);
	return result;	
}

