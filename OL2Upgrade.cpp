// OL2Upgrade.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OL2Upgrade.h"
#include "CatAttrib.h"
#include "CatObj.h"
#include "StatObj.h"
#include "IstoolDoc.h"




CString COL2Upgrade::orders_colnames[MAXCOLNAMES] ={"XTOTALSUM","XTOTSUMNET","XMYRABATT",
"XRABATT","XMINDERMENGE","XVERSAND","XZAHLUNG","XEXTRAPOS","XTAX0","XTAX1","XTAXP0","XTAXP1",
"XZAHLARTTEXT"}; 

CString COL2Upgrade::oitems_colnames[MAXCOLNAMES] ={"XTAXITEM"}; 

CString COL2Upgrade::usr_colnames[MAXCOLNAMES] ={"XINACTIVE"}; 

BOOL COL2Upgrade::orders_colfound[MAXCOLNAMES];
BOOL COL2Upgrade::oitems_colfound[MAXCOLNAMES];
BOOL COL2Upgrade::usr_colfound[MAXCOLNAMES];


// COL2Upgrade-Dialogfeld

IMPLEMENT_DYNAMIC(COL2Upgrade, CDialog)
COL2Upgrade::COL2Upgrade(CWnd* pParent /*=NULL*/)
	: CDialog(COL2Upgrade::IDD, pParent)
{
}

COL2Upgrade::~COL2Upgrade()
{
}

void COL2Upgrade::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COLLIST, m_collist);
	DDX_Control(pDX, IDC_COLLIST_MISSING, m_collist_missing);
}


BEGIN_MESSAGE_MAP(COL2Upgrade, CDialog)
	ON_BN_CLICKED(IDC_ANLEGEN, OnBnClickedAnlegen)
END_MESSAGE_MAP()

// COL2Upgrade-Meldungshandler

BOOL COL2Upgrade::OnInitDialog()
{
	CDialog::OnInitDialog();

	
	UpdateLists();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}


void  COL2Upgrade::UpdateLists()
{
	m_collist.ResetContent();
	m_collist_missing.ResetContent();
	
	//testen ob alle Elmente von colnames als benutzerdef. Felder vorhanden sind
	//nicht vorhandene Elemente markieren
	int i=0;
	while (	!(orders_colnames[i].IsEmpty()) && (i < MAXCOLNAMES) ) {

		orders_colfound[i] =  false;

		POSITION p = COrderItem::extra_attrib_name.GetHeadPosition();
		while(p) {
			CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(p);
			if (an->name ==	orders_colnames[i]) {
				orders_colfound[i] =  true;
				 m_collist.AddString("ORDERS." + an->name);
			}
			COrderItem::extra_attrib_name.GetNext(p);
		}
		if (orders_colfound[i] == false) {
			m_collist_missing.AddString("ORDERS." + orders_colnames[i]);
		}
		++i;
	}
	

	i=0;
	while (	!(oitems_colnames[i].IsEmpty()) && (i < MAXCOLNAMES) ) {

		oitems_colfound[i] =  false;

		POSITION p = COrderList::extra_attrib_name.GetHeadPosition();
		while(p) {
			CCatAttribName *an = COrderList::extra_attrib_name.GetAt(p);
			if (an->name ==	oitems_colnames[i]) {
				 oitems_colfound[i] =  true;
				 m_collist.AddString("OITEMS." + an->name);
			}
			COrderList::extra_attrib_name.GetNext(p);
		}
		if (oitems_colfound[i] == false) {
			m_collist_missing.AddString("OITEMS." + oitems_colnames[i]);
		}
		++i;
	}
	i=0;
	while (	!(usr_colnames[i].IsEmpty()) && (i < MAXCOLNAMES) ) {

		usr_colfound[i] =  false;

		POSITION p = CUserData::extra_attrib_name.GetHeadPosition();
		while(p) {
			CCatAttribName *an = CUserData::extra_attrib_name.GetAt(p);
			if (an->name ==	usr_colnames[i]) {
				 usr_colfound[i] =  true;
				 m_collist.AddString("USR." + an->name);
			}
			CUserData::extra_attrib_name.GetNext(p);
		}
		if (usr_colfound[i] == false) {
			m_collist_missing.AddString("USR." + usr_colnames[i]);
		}
		++i;
	}


}

void COL2Upgrade::OnBnClickedAnlegen()
{
	int i=0;
	while (	!(orders_colnames[i].IsEmpty()) && (i < MAXCOLNAMES) ) {
		if(!orders_colfound[i]) { // Feld anlegen
			CCatAttribName * an = new CCatAttribName();
			an->datatype = (CCatAttribName::BDD_DTYPE) 0; //Text/Zahlen
			an->SetSortType(an->datatype);
			an->name = orders_colnames[i];
			COrderItem::extra_attrib_name.AddTail(an); // eintragen

			if (! pISTOOLDOC->mystats.IsEmpty()) {
				// Auch bei den Auftragsdaten berücksichtigen
				CStatObj* stat = pISTOOLDOC->mystats.GetTail();
				if (stat) {
					POSITION p = stat->myorders.GetHeadPosition();
					while(p) {
						COrderItem *oi = stat->myorders.GetAt(p);
						CCatAttribData *ad = new CCatAttribData(an);
						ad->np = an; //Verweis auf namen merken
						oi->extra_attrib_data.AddTail(ad);
						stat->myorders.GetNext(p);
					}
				}
			}

			 pISTOOLDOC->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			 pISTOOLDOC->SetModifiedFlag(TRUE);

		}
		++i;
	}

	i=0;
	while (	!(oitems_colnames[i].IsEmpty()) && (i < MAXCOLNAMES) ) {
		if(!oitems_colfound[i]) { // Feld anlegen
			CCatAttribName * an = new CCatAttribName();
			an->datatype = (CCatAttribName::BDD_DTYPE) 0; //Text/Zahlen
			an->SetSortType(an->datatype);
			an->name = oitems_colnames[i];
			COrderList::extra_attrib_name.AddTail(an); // eintragen
			if (! pISTOOLDOC->mystats.IsEmpty()) {
				// Auch bei den Auftragsdaten berücksichtigen
				CStatObj* stat =  pISTOOLDOC->mystats.GetTail();
				if (stat) {
					POSITION p = stat->myorders.GetHeadPosition();
					while(p) {
						COrderItem *oi = stat->myorders.GetAt(p);
						POSITION pos = oi->mylist.GetHeadPosition();
						while(pos) {
							COrderList *op = oi->mylist.GetAt(pos);
							CCatAttribData *ad = new CCatAttribData(an);
							ad->np = an; //Verweis auf namen merken
							op->extra_attrib_data.AddTail(ad);
							oi->mylist.GetNext(pos);
						}
						oi->mylist.GetNext(p);
					}
				}
			}
			 pISTOOLDOC->SetModifiedFlag(TRUE);
			 pISTOOLDOC->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);


		}
		++i;
	}
	i=0;
	while (	!(usr_colnames[i].IsEmpty()) && (i < MAXCOLNAMES) ) {
		if(!usr_colfound[i]) { // Feld anlegen
			CCatAttribName * an = new CCatAttribName();
			an->datatype = (CCatAttribName::BDD_DTYPE) 0; //Text/Zahlen
			an->SetSortType(an->datatype);
			an->name = usr_colnames[i];
			CUserData::extra_attrib_name.AddTail(an); // eintragen
			POSITION p =  pISTOOLDOC->myuserlist.GetHeadPosition();
			while(p) {
				CUserData *ud = pISTOOLDOC->myuserlist.GetAt(p);
				CCatAttribData *ad = new CCatAttribData(an);
				ad->np = an; //Verweis auf namen merken
				ud->extra_attrib_data.AddTail(ad);
				pISTOOLDOC->myuserlist.GetNext(p);
			}
			pISTOOLDOC->SetModifiedFlag(TRUE);
			pISTOOLDOC->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
		}
		++i;
	}

	UpdateLists(); // Anzeige aktualisieren

}
