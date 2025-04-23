#include "stdafx.h"
#include ".\statdetailinfo.h"
#include "istooldoc.h"

CStatDetailInfo::CStatDetailInfo(CStatItem* pStat, CIstoolDoc* pDoc)
{
	m_pObj = (CObject*)pStat;
	m_pDoc = pDoc;
}

CStatDetailInfo::CStatDetailInfo(CStatUser* pStat, CIstoolDoc* pDoc)
{
	m_pObj = (CObject*)pStat;
	m_pDoc = pDoc;
}

CStatDetailInfo::CStatDetailInfo(CStatSearch* pStat, CIstoolDoc* pDoc)
{
	m_pObj = (CObject*)pStat;
	m_pDoc = pDoc;
}

/*** Nicht verwendet... Sessionid soll auch in CStatSearch gespeichert werden! ***/
//int CStatDetailInfo::getStatSearchesBySessionid(CString sessionid, CStatSearchList* pOut) {
//	int iFound = 0;
//	
//	if (!sessionid.GetLength()) return 0;
//
//	CStatObj* so = m_pDoc->mystats.GetHead();
//	if (so) {
//		POSITION pos = so->mysitems.GetHeadPosition();
//		while (pos) {
//			CStatItem* si = so->mysitems.GetAt(pos);
//			if (si->sessionid == sessionid) {
//				if (si->request == "search") {
//					// Suche entsprechendes CStatSearch
//					POSITION pos2 = so->mysearch.GetHeadPosition();
//					while (pos2) {
//						CStatSearch* ss = so->mysearch.GetAt(pos2);
//						if (ss->rtime == si->rtime) {
//							pOut->AddTail(ss);
//							iFound++;
//							break;
//						}
//						so->mysearch.GetNext(pos2);
//					}
//				}
//			}
//			so->mysitems.GetNext(pos);
//		}
//
//		
//	}
//
//	return iFound;
//}

// Ausgabe der Sessionübersicht (Verlauf)
void CStatDetailInfo::writeSessionOverview(CString sessionid, CStdioFile* pFile, CStatItem* pSelected) {
	CString dauer = "";
	int iDauer = 0;
	{
		CStatObj* so = m_pDoc->mystats.GetHead();
		if (so) {
			POSITION pos = so->myuser.GetHeadPosition();
			while (pos) {
				CStatUser* su = so->myuser.GetAt(pos);
				if (su->sessionid == sessionid) {
					iDauer += su->sessionlength;
				}
				so->myuser.GetNext(pos);
			}
			if(!dauer.GetLength()) dauer = "???";
		}
	}

	dauer.Format("%d", iDauer);


	// Sessionübersicht
	pFile->WriteString("<h1>Session&uuml;bersicht (Gesamtdauer: " + dauer + " min)</h1>");
	pFile->WriteString("<table><tr><th>Zeit</th><th>Seite</th><th>Aktion</th></tr>");

	CString sessid = sessionid;
	
	CStatObj *stat = (m_pDoc->mystats).GetHead();
	POSITION p = (stat->mysitems).GetHeadPosition();
	CStatItem* si;
	int i = 0;
	while (p) {
		si = (CStatItem*) stat->mysitems.GetAt(p);
		if (si->sessionid == sessid) {
			CString selected = "";
			CString highlight = "";

			if (si == pSelected) { selected = " class=\"selected\" ";  }
			CString title = "";
			CString descr = "";
			getStatInfoByRequest(si, &title, &descr);
			if (title == "" ) { title = descr; }
			if (si->request.Find("showd") == 0) {
				title = "Detailseite:&nbsp;" + si->productid;
			} else if (si->request.Find("placecart") == 0) {
				highlight = " class=\"placecart\" ";
				if (si->productid.GetLength()) {
					title = "WK:&nbsp;" + si->productid;
				}
			} else if (si->request.Find("order") == 0) {
				highlight = " class=\"order\" ";
			}
			
			pFile->WriteString("\
				<tr>\
					<td nowrap"+selected+highlight+">"+ si->rtime.Format("%d.%m.%y um %X") +"</td>\
					<td"+selected+highlight+">"+(title.GetLength()>30 ? title.Mid(0,30) + "..." : title)+"</td>\
					<td"+selected+highlight+">"+si->request+"</td>\
				</tr>");
		}
		stat->mysitems.GetNext(p);
		++i ;
	}

	pFile->WriteString("</table>");
}

// Ausgabe der Bestellinformationen, falls Besucher eine Bestellung durchgeführt hat
void CStatDetailInfo::writeOrderInfo(CString sessionid, CStdioFile* pFile) {
	if (!sessionid.GetLength()) return;

	// Daten aus Bestellung
	COrderItem* pOrder = NULL;
	{
		CStatObj* so = m_pDoc->mystats.GetHead();
		if (so) {
			POSITION pos = so->myorders.GetHeadPosition();
			while (pos) {
				COrderItem* oi = so->myorders.GetAt(pos);
				if (oi->sessionid == sessionid) {
					pOrder = oi;
					break;
				}
				so->myorders.GetNext(pos);
			}
		}
	}
	if (pOrder) {
		CString temp = "";
		temp.Format("%d", pOrder->GetOrderNr());
		pFile->WriteString("<h1>Bestellung: " + temp + "</h1>");
		pFile->WriteString("<table>");
		pFile->WriteString("<tr><td>Bestelldatum</td><td>" + pOrder->rtime.Format("%d.%m.%y um %X") + "</td></tr>");
		pFile->WriteString("<tr><td>Name</td><td>" + pOrder->name + ", " + pOrder->vorname + "</td></tr>");
		pFile->WriteString("<tr><td>Firma</td><td>" + pOrder->firma + "</td></tr>");
		pFile->WriteString("<tr><td>Email</td><td>" + pOrder->email + "</td></tr>");
		pFile->WriteString("<tr><td>Telefon</td><td>" + pOrder->tel + "</td></tr>");
		pFile->WriteString("</table><br>");
	}

	// Bestellübersicht (Artikel)?
}

// Erzeugt die Ausgabe zum CStat...,
// speichert die Daten in einer HTML-Datei 
// und gibt den Pfad der Datei zurück 
CString CStatDetailInfo::generateInfoHtml() {
	CString path = m_pDoc->m_shop.m_Catalog + "\\_statinfotmp.html";

	CStdioFile html;

	if (!html.Open(path, CFile::modeCreate | CFile::modeWrite)) {
		return "";
	} 

	// HTML Head Start
	html.WriteString("\
<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01 Transitional//EN\">\n\
<html><head><title>Statistik</title>\n\
<meta http-equiv=\"Content-Type\" content=\"text/html; charset=iso-8859-1\">\n\
<style type=\"text/css\">\n\
<!--\n\
* { font-family: Arial, Helvetica, sans-serif;	font-size: 10px; }\n\
table { empty-cells:show; margin-top:5px; }\n\
td { font-family: Arial, Helvetica, sans-serif;	font-size: 10px; border-top: 1px none #000000; border-right: 1px none #000000;	border-bottom: 1px dashed #000000;	border-left: 1px none #000000; }\n\
td.order { background-color:#FF8989; }\
td.placecart { background-color:#FFDDDD; }\
td.selected { background-color:#AAFFAA; }\n\
th { font-family: Arial, Helvetica, sans-serif;	font-size: 10px; color:#FFFF00; background-color:#0000FF; }\n\
h1 { font-family: Arial, Helvetica, sans-serif;	font-size: 14px; margin:2px; }\n\
.adsource { float:right; }\n\
.pagedescr { padding:2px; color:gray; margin:1px; margin-left:10px; }\n\
-->\n\
</style>\n\
</head><body>");


	if (m_pObj->GetRuntimeClass()->m_lpszClassName == "CStatItem") { /*** CStatItem ***/
		CStatItem* pStatItem = (CStatItem*) m_pObj;
		// Überschrift
		html.WriteString("<h1>Eintrag vom " + pStatItem->rtime.Format("%d.%m.%y um %X") + "</h1>");
		CString title = "";
		CString descr = "";
		getStatInfoByRequest(pStatItem, &title, &descr);
		html.WriteString("<h1>"+title+"</h1>");
		html.WriteString("<div class=\"pagedescr\">" + descr + "</div>");
		
		html.WriteString("<table>");		
		//html.WriteString("<tr><td>Zeit</td><td>" +  + "</td></tr>");
	
		CString kundenextrainfo = "";
		if (pStatItem->kundennr != "") {
			CUserData* pu = m_pDoc->myuserlist.FindByKundennr(pStatItem->kundennr);
			if (pu) {
				kundenextrainfo += " (" + pu->Getname() + ", " + pu->Getvorname() + ", " + pu->Getfirma() + ")";
			}
		}

		CString kundeninfo = pStatItem->kundennr + kundenextrainfo;
		if (!kundeninfo.GetLength()) { kundeninfo = "---"; }
		html.WriteString("<tr><td>Kundennr</td><td>" + kundeninfo + "</td></tr>");
		html.WriteString("<tr><td>Sessionid</td><td>" + pStatItem->sessionid + "</td></tr>");
		html.WriteString("<tr><td>Aktion</td><td>" + pStatItem->request + "</td></tr>");
		html.WriteString("<tr><td>Client</td><td>" + pStatItem->client + "</td></tr>");
		html.WriteString("<tr><td>Artikel</td><td>" + (pStatItem->productid.GetLength() ? pStatItem->productid : CString("&nbsp;")) + "</td></tr>");
		html.WriteString("<tr><td>H&auml;ndler</td><td>" + pStatItem->haendlerid + "</td></tr>");
		html.WriteString("<tr><td>Browser</td><td>" + pStatItem->browser + "</td></tr>");
		html.WriteString("<tr><td nowrap>WK-Summe</td><td>" + (pStatItem->wkprodsum.GetLength() ? pStatItem->wkprodsum : CString("&nbsp;")) + "</td></tr>");
		html.WriteString("<tr><td>adsource</td><td>" + (pStatItem->adsource.GetLength() ? pStatItem->adsource : CString("&nbsp;")) + "</td></tr>");
		html.WriteString("</table><br>");

		writeOrderInfo(pStatItem->sessionid, &html);
		writeSessionOverview(pStatItem->sessionid, &html, pStatItem);
		
	} else if (m_pObj->GetRuntimeClass()->m_lpszClassName == "CStatUser") {
		CString tempintval = "";
		CStatUser* pStatUser = (CStatUser*) m_pObj;
		/*
		pStatUser->browser
		pStatUser->client
		pStatUser->haendlerid
		pStatUser->incartcnt
		pStatUser->kundennr
		pStatUser->ordercnt
		pStatUser->rtime
		pStatUser->sessionid
		pStatUser->sessionlength
		*/
		// Überschrift
		html.WriteString("<h1>Eintrag vom " + pStatUser->rtime.Format("%d.%m.%y um %X") + "</h1>");
		CString title = "";
		CString descr = "";
		//getStatInfoByRequest(pStatItem, &title, &descr);
		html.WriteString("<h1>"+title+"</h1>");
		html.WriteString("<div class=\"pagedescr\">" + descr + "</div>");
		
		html.WriteString("<table>");		
		//html.WriteString("<tr><td>Zeit</td><td>" +  + "</td></tr>");
	
		CString kundenextrainfo = "";
		if (pStatUser->kundennr != "") {
			CUserData* pu = m_pDoc->myuserlist.FindByKundennr(pStatUser->kundennr);
			if (pu) {
				kundenextrainfo += " (" + pu->Getname() + ", " + pu->Getvorname() + ", " + pu->Getfirma() + ")";
			}
		}

		CString kundeninfo = pStatUser->kundennr + kundenextrainfo;
		if (!kundeninfo.GetLength()) { kundeninfo = "---"; }
		html.WriteString("<tr><td>Kundennr</td><td>" + kundeninfo + "</td></tr>");
		html.WriteString("<tr><td>Sessionid</td><td>" + pStatUser->sessionid + "</td></tr>");

		tempintval.Format("%u min", pStatUser->sessionlength);
		html.WriteString("<tr><td>Dauer</td><td>" + tempintval + "</td></tr>");
		
		tempintval.Format("%d", pStatUser->incartcnt);
		html.WriteString("<tr><td>Warenkorb</td><td>" + tempintval + "</td></tr>");

		tempintval.Format("%d", pStatUser->ordercnt);
		html.WriteString("<tr><td>Bestellung</td><td>" + tempintval + "</td></tr>");

		CString abbruch = "";
		if ((pStatUser->ordercnt == 0) && (pStatUser->incartcnt)) 
			abbruch = "Abbruch";
		else if (pStatUser->ordercnt > 0)
			abbruch = "Kauf";
		else 
			abbruch = "n.a.";
		html.WriteString("<tr><td>Abbruch</td><td>" + abbruch + "</td></tr>");

		html.WriteString("<tr><td>Client</td><td>" + pStatUser->client + "</td></tr>");
		html.WriteString("<tr><td>H&auml;ndler</td><td>" + pStatUser->haendlerid + "</td></tr>");
		html.WriteString("<tr><td>Browser</td><td>" + pStatUser->browser + "</td></tr>");
		html.WriteString("</table><br><br>");


		writeOrderInfo(pStatUser->sessionid, &html);
		writeSessionOverview(pStatUser->sessionid, &html, NULL);

		
	} else if (m_pObj->GetRuntimeClass()->m_lpszClassName == "CStatSearch") {
		CString tempintval = "";
		CStatSearch* pStatSearch = (CStatSearch*) m_pObj;

		CString sessid = pStatSearch->sessionid;
		
		if (!sessid.GetLength()) {
			// Wegen alten Statistikdaten, da wurde keine Sessionid gespeichert
			CStatObj* so = m_pDoc->mystats.GetHead();
			if (so) {
				POSITION pos = so->mysitems.GetHeadPosition();
				while (pos) {
					CStatItem* si = so->mysitems.GetAt(pos);
					if (si->rtime == pStatSearch->rtime) {
						sessid = si->sessionid;
						break;
					}
					so->mysitems.GetNext(pos);
				}
			}
		}
		
		// Überschrift
		html.WriteString("<h1>Eintrag vom " + pStatSearch->rtime.Format("%d.%m.%y um %X") + "</h1>");
		CString title = pStatSearch->searchword;
		CString descr = pStatSearch->foundcnt;
		//getStatInfoByRequest(pStatItem, &title, &descr);
		html.WriteString("<h1>Suche nach "+ title +"</h1>");
		html.WriteString("<div class=\"pagedescr\">Anzahl Suchergebnisse: " + descr + "</div>");
		
		html.WriteString("<table>");		
		//html.WriteString("<tr><td>Zeit</td><td>" +  + "</td></tr>");
	
		CString kundenextrainfo = "";
		if (pStatSearch->kundennr != "") {
			CUserData* pu = m_pDoc->myuserlist.FindByKundennr(pStatSearch->kundennr);
			if (pu) {
				kundenextrainfo += " (" + pu->Getname() + ", " + pu->Getvorname() + ", " + pu->Getfirma() + ")";
			}
		}

		CString kundeninfo = pStatSearch->kundennr + kundenextrainfo;
		if (!kundeninfo.GetLength()) { kundeninfo = "---"; }
		html.WriteString("<tr><td>Kundennr</td><td>" + kundeninfo + "</td></tr>");
		if (sessid.GetLength()) {
			html.WriteString("<tr><td>Sessionid</td><td>" + sessid + "</td></tr>");
		}
		html.WriteString("<tr><td>Client</td><td>" + pStatSearch->client + "</td></tr>");
		html.WriteString("<tr><td>H&auml;ndler</td><td>" + pStatSearch->haendlerid + "</td></tr>");
		html.WriteString("<tr><td>Browser</td><td>" + pStatSearch->browser + "</td></tr>");
		html.WriteString("</table><br><br>");

		writeOrderInfo(sessid, &html);
		writeSessionOverview(sessid, &html, NULL);
	} else {
		html.WriteString("unknown Statobj...");
	}
	
	html.WriteString("</body></html>");
	html.Close();

	return path;
}

// Liefert den Titel und die Beschreibung einer Seite.
// Zur Bestimmung der Seite wird der request-Str verwendet.
void CStatDetailInfo::getStatInfoByRequest(CStatItem *pStatItem, CString *outTitle, CString *outDescr) {
	CString request = pStatItem->request;
	*outTitle = "";
	*outDescr = "";

	if (request.Find("showbyname") == 0) {		// Seite byname
		*outTitle = request.Right(request.GetLength() - 10);
		CPage* pPage = m_pDoc->mypages.FindByPageTitle(*outTitle);
		if (pPage) {
			CString pgid = "";
			pgid.Format("%d", pPage->GetIntIdNr());
			*outTitle = pPage->GetTitel();
			if (*outTitle == "") { *outTitle = " (Seite Nr. " + pgid + ")"; }
			*outDescr = (CString)pPage->GetDescription();
			// Auf 200 Zeichen begrenzen
			if (outDescr->GetLength() > 200) { *outDescr = outDescr->Mid(0,200); }
		}
	} else if (request.Find("showd") == 0) {	// Detailseite
		*outTitle = "Detailseite";
		*outDescr = ""; // Artikelbeschreibung?
		POSITION pos = m_pDoc->myitems.GetHeadPosition();
		while (pos) {
			CItem* pi = m_pDoc->myitems.GetAt(pos);
			if (CString(pi->GetIdNr()) == pStatItem->productid) {
				*outDescr = CString(pi->GetDescription());
				if (outDescr->GetLength() > 200) { *outDescr = outDescr->Mid(0, 200); }
				break;
			}
			m_pDoc->myitems.GetNext(pos);
		}		
	} else if (	(request.Find("showwk") == 0) ||
				(request.Find("chgzahl") == 0) || 
				(request.Find("chgzone") == 0) || 
				(request.Find("placecart") == 0)) { // Irgendwas im WK
		*outTitle = "Warenkorb";
	} else if (request.Find("showidfr") == 0) {		// Bestellformular
		*outTitle = "Bestellformular";
	} else if (request.Find("orderstep2") == 0) {	// Bestellschritt 2
		*outTitle = "Bestellschritt 2";
	} else if (request.Find("orderstep3") == 0) {	// Bestellschritt 3
		*outTitle = "Bestellschritt 3";
	} else if (request.Find("orderstep4") == 0) {	// Bestellschritt 4
		*outTitle = "Bestellschritt 4";
	} else if (request.Find("show") == 0) {			// Normaler Seitenaufruf
		CString pgid = request.Right(request.GetLength() - 4);
		CPage* pPage = m_pDoc->mypages.FindByPageId(atoi(pgid));
		if (pPage) {
			*outTitle = pPage->GetTitel();
			if (*outTitle == "") { *outTitle = " (Seite Nr. " + pgid + ")"; }
			*outDescr = (CString)pPage->GetDescription();
			if (outDescr->GetLength() > 200) { *outDescr = outDescr->Mid(0,200); }
		} else {
			*outTitle = request;
		}
	} else if (request.Find("login") == 0) {		// loginseite
		*outTitle = "Login";
	} else if (request.Find("order") == 0) {		// Bestellung
		*outTitle = "Bestellung";
	} else {										// Alles andere...
		*outTitle = request;

		// Form-Aufrufe haben als Request nur die PGID.
		BOOL bNum = TRUE;
		for (int i = 0; i < request.GetLength(); i++) {
			if (!isdigit(request[i])) {
				bNum = FALSE;
				break;
			}
		}
		if (bNum) {
			CPage* pPage = m_pDoc->mypages.FindByPageId(atoi(request));
			if (pPage) {
				*outTitle = pPage->GetTitel();
				if (*outTitle == "") { *outTitle = " (Seite Nr. " + request + ")"; }
				*outDescr = (CString)pPage->GetDescription();
				if (outDescr->GetLength() > 200) { *outDescr = outDescr->Mid(0,200); }
			}
		} 
	}
}

CStatDetailInfo::~CStatDetailInfo(void)
{
}
