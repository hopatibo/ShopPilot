// Admin.cpp: Implementierung der Klasse CAdmin.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Admin.h"
#include "../Istool.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CAdmin::CAdmin()
{
	LockFile = "";
	LockFileChanged = FALSE;
	CString username = ""; username.GetEnvironmentVariable("USERNAME");
	CString computername = ""; computername.GetEnvironmentVariable("COMPUTERNAME");
	userstring = username + "@" + computername + "\r\n";
	m_bActiveSession = FALSE;
}


CTypedPtrList < CObList, CAdmUser*> CAdmin::users;
CString CAdmin::userstring;
CStringList CAdmin::activeuser_list;

CAdmin::~CAdmin()
{
	UnRegisterUser();
}


BOOL CAdmin::RegisterUser()
{
	CFile *pOpenLockFile;
	pOpenLockFile = NULL;
	CFile *pPriviligeFile;
	CString filename = ProjectDir + PRIVFILE;
	BOOL AccessAollwed = FALSE;
	
	// open privileges
	TRY
	{
	    pPriviligeFile = new CFile(filename,CFile::modeRead);
	}
	CATCH( CFileException, fe ) {
		AfxMessageBox(
				"Kein Zugriff\n" + 
				filename + " kann nicht geöffnet werden");
		return FALSE;
	}
	END_CATCH

	CArchive ar(pPriviligeFile,CArchive::load);
	users.RemoveAll();
	users.Serialize(ar);
	pPriviligeFile->Close();

	if (LockFileChanged) { //User aus altem File austragen
		UnRegisterUser();
	}
retry:
	TRY
	{
		// user@host anhängen
		pOpenLockFile = new CFile(LockFile,
		CFile::modeCreate | CFile::modeNoTruncate | CFile::modeReadWrite | CFile::shareExclusive);
		char buffer[4096];
		int len = pOpenLockFile->Read(buffer,4095);
		buffer[len] = 0;
		CString buf(buffer);
		CString env = "";
		env.GetEnvironmentVariable("USERNAME");
		if (UserOpenAllowed(env,buf)) {
			AccessAollwed = TRUE;
			pOpenLockFile->SeekToEnd();
			pOpenLockFile->Write(userstring,userstring.GetLength());
		}
		pOpenLockFile->Close();
		delete pOpenLockFile;
	}
	CATCH( CFileException, fe )
	{
		if ((fe->m_cause = 11) && (fe->m_lOsError == 32))
			if (! ((CIstoolApp*) AfxGetApp())->AutoFlag ) {
				if (IDRETRY  == AfxMessageBox(
					"Zugriffskonflikt:\nDie Locking-Datei " + 
					LockFile +
					"\nist bereits durch einen anderen Benutzer geöffnet oder\n" +
					"ShopPilot konnte nicht regulär beendet werden.",MB_RETRYCANCEL)
					)
					goto retry;
			}
		if (pOpenLockFile) {
			pOpenLockFile->Close();
			delete pOpenLockFile;
		}
		return FALSE;
	}
	END_CATCH

	if (!AccessAollwed && !((CIstoolApp*) AfxGetApp())->AutoFlag) 
		AfxMessageBox((CString) "Sie haben keinen Zugriff:\n" +
					  "Die Projektdatei ist derzeit durch\n" +
 		              "andere Benutzer belegt\n");

	if (AccessAollwed) {
		m_bActiveSession = TRUE;
	}

	return AccessAollwed;
}

BOOL CAdmin::UnRegisterUser()
{
	CFile *pOpenLockFile;
	CString filename;
	pOpenLockFile = NULL;
	
	//  kein Eintrag
	if(userstring.IsEmpty()) return TRUE;

	if (!m_bActiveSession) return TRUE;
	
	if (LockFileChanged) { //User aus altem File austragen
		filename = OldLockFile;
	} else {
		filename = LockFile;
	}

	if (!filename.GetLength()) {
		// Noch kein Projekt geöffnet ?!
		return TRUE;
	}

	// Immer anlegen... modeNoTruncate kann nur in Verbindung mit modeCreate verwendet werden
	// Falls Datei schon existiert wird Inhalt NICHT gelöscht (modeNoTruncate)
	// Ohne das modeCreate kommt eine Exception falls 
	//  a) keine ilk Datei existiert UND
	//	b) multiuser==default
	pOpenLockFile = new CFile(filename,
		CFile::modeCreate | CFile::modeNoTruncate | CFile::modeReadWrite | CFile::shareExclusive);

	char buffer[4096];
	int len = pOpenLockFile->Read(buffer,4095);
	buffer[len] = 0;
	CString buf(buffer);
	len = 0;
	pOpenLockFile->SeekToBegin();

	int pos;
	while( (pos = buf.Find("\r\n")) >= 0) {
		CString line = buf.Left(pos);
		buf = buf.Right(buf.GetLength() - pos - 2);
		if (!((line + "\r\n") == userstring)) {
			pOpenLockFile->Write(line + "\r\n",line.GetLength()+2);
			len += line.GetLength()+2;
		}
	}
	pOpenLockFile->SetLength(len);
	pOpenLockFile->Close();
	OldLockFile ="";
	LockFileChanged = FALSE;

	return TRUE;
}

int CAdmin::GetUserGroups(CString uname) {
	POSITION pos = users.GetHeadPosition();
	CAdmUser* pu;
	CString username;

	if (!uname.GetLength())  // kein Parameter
		username.GetEnvironmentVariable("USERNAME");
	else 
		username = uname;

	while (pos) {
		pu =  users.GetAt(pos);
		if (pu->user.CompareNoCase(username) == 0) {
			return pu->groups;
		}
		users.GetNext(pos);
	}
	return -1;
};

CString CAdmin::GetUserGroupsString(CString uname) {
	POSITION pos = users.GetHeadPosition();
	CAdmUser* pu;
	CString username;

	if (!uname.GetLength())  // kein Parameter
		username.GetEnvironmentVariable("USERNAME");
	else 
		username = uname;
	CString retval = username + ":";

	while (pos) {
		pu =  users.GetAt(pos);
		if (pu->user.CompareNoCase(username) == 0) {
			if (pu->groups & CLASS_admin) retval += "ad ";
			if (pu->groups & CLASS_catalog_manager) retval += "cm ";
			if (pu->groups & CLASS_order_manager) retval += "om ";
			if (pu->groups & CLASS_general_manager) retval += "gm ";
		}
		users.GetNext(pos);
	}
	return retval;
};

BOOL CAdmin::OperationAllowed(unsigned int op) {
	return TRUE;	
};


BOOL CAdmin::ExclusiveOpenAllowed()
{
	CFile *pOpenLockFile;
	CString filename;
	pOpenLockFile = NULL;

	if (LockFileChanged) { //User aus altem File austragen
		UnRegisterUser();
	}

	filename = LockFile;
	BOOL LockedByOther = FALSE; 
	CString line;

retry:
	TRY
	{
		pOpenLockFile = new CFile(LockFile,
			CFile::modeCreate | CFile::modeNoTruncate | CFile::modeReadWrite | CFile::shareExclusive);
		if (pOpenLockFile->GetLength() == 0) {
				pOpenLockFile->Write(userstring,userstring.GetLength());
				m_bActiveSession = TRUE;
		} else {
			LockedByOther = TRUE;
			char buffer[2048];
			int len = pOpenLockFile->Read(buffer,2047);
			buffer[len] = 0;
			CString buf(buffer);
			len = 0;
			int pos;
			if ( (pos = buf.Find("\r\n")) >= 0) {
				line = buf.Left(pos);
			}
		}
	}
	CATCH( CFileException, fe )
	{
	if ((fe->m_cause = 11) && (fe->m_lOsError == 32)) 
		// nicht, wenn auto Betrieb
		if (! ((CIstoolApp*) AfxGetApp())->AutoFlag ) {
			if (IDRETRY  == AfxMessageBox(
				"Zugriffskonflikt:\nDie Locking-Datei " + 
				LockFile +
				"\nist bereits durch einen anderen Benutzer geöffnet oder\n" +
				"ShopPilot konnte nicht regulär beendet werden.",MB_RETRYCANCEL)
				)
				goto retry;
		}
		return FALSE;
	}
	END_CATCH
		
	pOpenLockFile->Close(); 
	delete pOpenLockFile;

	if (LockedByOther && !((CIstoolApp*) AfxGetApp())->AutoFlag )
		AfxMessageBox((CString) "Sie haben keinen Zugriff:\n" +
					  "Die Projektdatei ist derzeit durch\n" +
 		               line + " belegt\n");

	return !LockedByOther;
}


// ermittelt pfad des lockfiles aus pfad des dokuments
// und gibt Dokumentdir zurück 
CString CAdmin::GetFilenames(CString PathName) {
	char buf[256];
	CString name;
	BOOL nameflag=FALSE;

	strcpy_s(buf,PathName);
	int l = strlen(buf);
	for (int s = l-1; s > 0;  --s) {
		if (buf[s] == '\\') {
			buf[s] = NULL;
			break;
		}
		if (nameflag) name = buf[s] + name;
		if (buf[s] =='.') nameflag = TRUE;
	}
	CString NewLockFile = (CString) buf + "\\" + name + ".ilk"; 
	if (!LockFile.IsEmpty() && (NewLockFile != LockFile)) {
		LockFileChanged = TRUE;
		OldLockFile = LockFile;
	} else {
		LockFileChanged = FALSE;
	}
	LockFile = NewLockFile;
	ProjectDir = buf;
	return buf;
}
// Buffer enthält die eingelesene ilk-Datei
BOOL CAdmin::UserOpenAllowed(CString user, CString &buf)
{
	int pos = -1;

	activeuser_list.RemoveAll();

	while( (pos = buf.Find("\r\n")) >= 0) {
		CString line = buf.Left(pos);
		buf = buf.Right(buf.GetLength() - pos - 2);
		int temp = 0;
		CString user = buf.Tokenize("@",temp);
		activeuser_list.AddHead(user);		
	}

	// Regeln
	BOOL isad_active = FALSE; // wenn Admin eingelogt nur GM erlauben	
	BOOL iscm_active = FALSE; // wenn CM eingelogt keinen CM erlauben
	BOOL isom_active = FALSE; // wenn OM eingelogt keinen OM erlauben

	POSITION p = activeuser_list.GetHeadPosition();
	while (p) {
		int groups = GetUserGroups(activeuser_list.GetAt(p));
		if (groups & CLASS_admin) isad_active = TRUE;
		if (groups & CLASS_catalog_manager) iscm_active = TRUE;
		if (groups & CLASS_order_manager) isom_active = TRUE;
		activeuser_list.GetNext(p);
	}
	int mygroups = GetUserGroups(user);
	if ((mygroups & CLASS_admin) && (isad_active || iscm_active || isom_active)) {
		return FALSE;
	}
	if ((mygroups & CLASS_catalog_manager) && (isad_active || iscm_active )) {
		return FALSE;
	}
	if ((mygroups & CLASS_order_manager) && (isad_active || isom_active )) {
		return FALSE;
	}
	return TRUE;
}