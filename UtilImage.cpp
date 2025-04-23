#include "stdafx.h"
#include ".\utilimage.h"
#include "math.h"
#include "cximage\ximage.h"
#include "util.h"
#include "istooldoc.h"
#include <shlobj.h>
#include <afxpriv.h>


using namespace nsCxImage;

CUtilImage::CUtilImage(void)
{
}

CUtilImage::~CUtilImage(void)
{
}

int CUtilImage::getType(CString filename)
{
	int type = 0;

	int index = filename.ReverseFind('.');
	if (index == -1) { return CXIMAGE_FORMAT_UNKNOWN; }
    CString ext = filename.Right(filename.GetLength()-index-1).MakeLower(); 

	if (ext == "bmp")					type = CXIMAGE_FORMAT_BMP;
#if CXIMAGE_SUPPORT_JPG
	else if (ext=="jpg"||ext=="jpeg")	type = CXIMAGE_FORMAT_JPG;
#endif
#if CXIMAGE_SUPPORT_GIF
	else if (ext == "gif")				type = CXIMAGE_FORMAT_GIF;
#endif
#if CXIMAGE_SUPPORT_PNG
	else if (ext == "png")				type = CXIMAGE_FORMAT_PNG;
#endif
#if CXIMAGE_SUPPORT_MNG
	else if (ext=="mng"||ext=="jng")	type = CXIMAGE_FORMAT_MNG;
#endif
#if CXIMAGE_SUPPORT_ICO
	else if (ext == "ico")				type = CXIMAGE_FORMAT_ICO;
#endif
#if CXIMAGE_SUPPORT_TIF
	else if (ext=="tiff"||ext=="tif")	type = CXIMAGE_FORMAT_TIF;
#endif
#if CXIMAGE_SUPPORT_TGA
	else if (ext=="tga")				type = CXIMAGE_FORMAT_TGA;
#endif
#if CXIMAGE_SUPPORT_PCX
	else if (ext=="pcx")				type = CXIMAGE_FORMAT_PCX;
#endif
#if CXIMAGE_SUPPORT_WBMP
	else if (ext=="wbmp")				type = CXIMAGE_FORMAT_WBMP;
#endif
#if CXIMAGE_SUPPORT_WMF
	else if (ext=="wmf"||ext=="emf")	type = CXIMAGE_FORMAT_WMF;
#endif
#if CXIMAGE_SUPPORT_J2K
	else if (ext=="j2k"||ext=="jp2")	type = CXIMAGE_FORMAT_J2K;
#endif
#if CXIMAGE_SUPPORT_JBG
	else if (ext=="jbg")				type = CXIMAGE_FORMAT_JBG;
#endif
#if CXIMAGE_SUPPORT_JP2
	else if (ext=="jp2"||ext=="j2k")	type = CXIMAGE_FORMAT_JP2;
#endif
#if CXIMAGE_SUPPORT_JPC
	else if (ext=="jpc"||ext=="j2c")	type = CXIMAGE_FORMAT_JPC;
#endif
#if CXIMAGE_SUPPORT_PGX
	else if (ext=="pgx")				type = CXIMAGE_FORMAT_PGX;
#endif
#if CXIMAGE_SUPPORT_RAS
	else if (ext=="ras")				type = CXIMAGE_FORMAT_RAS;
#endif
#if CXIMAGE_SUPPORT_PNM
	else if (ext=="pnm"||ext=="pgm"||ext=="ppm") type = CXIMAGE_FORMAT_PNM;
#endif
	else type = CXIMAGE_FORMAT_UNKNOWN;

	return type;
}

bool CUtilImage::parseFilepath(CString filepath, CString catdir, CParsedFilepath &out) {
	filepath.Replace("/", "\\");
	
	if (filepath.GetLength()) {
		int index = filepath.ReverseFind('\\');

		if (index > -1) {
			out.strPathtofile = filepath.Left(index);
			filepath.Delete(0, index+1);

			if (out.strPathtofile.Find(":\\") == 1) {
                out.bIsAbsolutePath = true;
				CString tmp = out.strPathtofile;
				if (tmp.Find(catdir) == 0) {
					tmp.Delete(0, catdir.GetLength());
					if (tmp.GetAt(0) == '\\') tmp.Delete(0, 1);
					out.strRelPathtofile = tmp;
					out.bIsInCatdir = true;
				} else {
					out.strRelPathtofile = "";
					out.bIsInCatdir = false;
				}
			} else {
				out.strRelPathtofile = out.strPathtofile;
				out.strPathtofile = catdir + "\\" + out.strRelPathtofile;
				out.bIsAbsolutePath = false;
				out.bIsInCatdir = true;
			}

		} else {
			out.strRelPathtofile = "";
			out.strPathtofile = catdir;
			out.bIsAbsolutePath = false;
			out.bIsInCatdir = true;
		}

		index = filepath.ReverseFind('.');
		if (index > -1) {
			out.strName = filepath.Left(index);
			filepath.Delete(0, index+1);
			out.strExt = filepath;
		} else {
			return false;
		}

		out.strRelPathtofileHtml = out.strRelPathtofile;
		out.strRelPathtofileHtml.Replace("\\", "/");
		out.strAbsFilePath = out.strPathtofile + "\\" + out.strName + "." + out.strExt;

		return true;
	}

	return false;
}

CUtilImage::ScaleResult CUtilImage::copyResized(
		CString fileIn, 
		CString fileOut, 
		unsigned int width,
		unsigned int height,
		CIstoolDoc* pDoc,
		CStringList *pErrorsOut,
		CString fileBranding,
		int nBrandingTransparency,
		Position brandingPosition,
		int crBackground)  // Falls > -1 werden Ränder aufgefüllt
{
	ScaleResult res = ScaleResult::resOk;

	int typein = CUtilImage::getType(fileIn);
	int typeout = CUtilImage::getType(fileOut);
	int typebranding = CUtilImage::getType(fileBranding);

	if (typein == CXIMAGE_FORMAT_UNKNOWN) {
		CString error = "Dateityp der Eingabedatei nicht unterstützt! "+fileIn;
		if (pErrorsOut) pErrorsOut->AddTail(error);
		else AfxMessageBox(error);
		return ScaleResult::resError;
	}
	if (typeout == CXIMAGE_FORMAT_UNKNOWN) {
		CString error = "Dateityp der Ausgabedatei nicht unterstützt! "+fileOut;
		if (pErrorsOut) pErrorsOut->AddTail(error);
		else AfxMessageBox(error);
		return ScaleResult::resError;
	}
	if (fileBranding.GetLength() && (typebranding == CXIMAGE_FORMAT_UNKNOWN)) {
		CString error = "Dateityp der Brandingdatei nicht unterstützt! "+fileBranding;
		if (pErrorsOut) pErrorsOut->AddTail(error);
		else AfxMessageBox(error);
		return ScaleResult::resError;
	}


	DWORD nWidth = width;
	DWORD nHeight = height;
	
	// Quelldatei laden
	CxImage imin;
	if (!imin.Load(fileIn, typein)) {
		CString msg = "Datei nicht gefunden (" + fileIn + ")";
		if (pErrorsOut) pErrorsOut->AddTail(msg);
		else AfxMessageBox(msg);
		return ScaleResult::resError;
	}

	{
		// Bestimmung der Zieldimensionen
		DWORD inwidth = imin.GetWidth();
		DWORD inheight = imin.GetHeight();
		double factor = (double)inheight / (double)inwidth;

		if (nWidth && nHeight) {
			//TRACE("*** (%d x %d) -> ", inwidth, inheight);
			// Einpassen in eine Box mit den angegebenen Dimensionen
			int diffWidth = nWidth - inwidth;
			int diffHeight = nHeight - inheight;
			if (diffWidth < diffHeight) {
				// Höhe anpassen
				nHeight = (int)((double)nWidth * factor);
			} else {
				// Breite anpassen
				nWidth = (int)((double)nHeight / factor);
			}
			//TRACE("(%d x %d)\n", nWidth, nHeight);
		} else if (!nWidth && nHeight) {
			nWidth = (int)ceil((double)nHeight / factor);
		} else if (nWidth && !nHeight) {
			nHeight = (int)ceil((double)nWidth * factor);
		} else if (!nWidth && !nHeight) {
			nWidth = inwidth;
			nHeight = inheight;
		}
	}

	// Skalierung durchführen
	CxImage imout;

	if (!imin.Resample2(nWidth, nHeight, CxImage::InterpolationMethod::IM_BICUBIC2, CxImage::OverflowMethod::OM_TRANSPARENT, &imout)) {
		if (pErrorsOut) pErrorsOut->AddTail("Bild konnte nicht skaliert werden.");
		else AfxMessageBox("Bild konnte nicht skaliert werden. Abbruch.");
		return ScaleResult::resError;
	}

	if ((int)crBackground > -1) {
		RGBQUAD fc;
		CUtilImage::cr2RGB(crBackground, fc.rgbRed, fc.rgbGreen, fc.rgbBlue);
		imout.Expand(width, height, fc);
	}

	// Branding durchführen?
	if (fileBranding != "") {
		CxImage branding;

		// Branding laden
		if (!branding.Load(fileBranding, typebranding)) {
			CString msg = "Datei nicht gefunden (" + fileBranding + ")";
			if (pErrorsOut) pErrorsOut->AddTail(msg);
			else AfxMessageBox(msg);
			return ScaleResult::resError;
		}

		// Branding muss skaliert werden
		if ((branding.GetWidth() > imout.GetWidth()) || (branding.GetHeight() > imout.GetHeight())) {
			if (pErrorsOut) {
				pErrorsOut->AddTail("Die Brandingdatei ist grösser als die Ausgabedatei.");
				pErrorsOut->AddTail("Die Brandingdatei wird automatisch herunterskaliert.");
			} else {
				CString error = "Die Brandingdatei ist grösser als die Ausgabedatei.\nDie Brandingdatei wird automatisch herunterskaliert.";
				AfxMessageBox(error);
			}

			res = ScaleResult::resWarning;
			int diffx = branding.GetWidth() - imout.GetWidth();
			int diffy = branding.GetHeight() - imout.GetHeight();
			
			CParsedFilepath pfp;
			if (!CUtilImage::parseFilepath(fileBranding, pDoc->m_shop.m_Catalog, pfp)) {
				if (pErrorsOut) pErrorsOut->AddTail("ungültige Brandingdatei");
				else AfxMessageBox("Ungültige Brandingdatei! Abbruch.");
				return ScaleResult::resError;	
			}

			CString fileBrandingTemp = CUtil::GetSystemTempDir() + "\\" + pfp.strName + "." + pfp.strExt;

			if (diffx > diffy) {
				if (!CUtilImage::copyResized(fileBranding, fileBrandingTemp, imout.GetWidth(), 0, pDoc)) {
					if (pErrorsOut) pErrorsOut->AddTail("ungültige Brandingdatei");
					else AfxMessageBox("Ungültige Brandingdatei! Abbruch.");
					return CUtilImage::ScaleResult::resError;	
				}
			} else {
				if (!CUtilImage::copyResized(fileBranding, fileBrandingTemp, 0, imout.GetHeight(), pDoc)) {
					if (pErrorsOut) pErrorsOut->AddTail("ungültige Brandingdatei");
					else AfxMessageBox("Ungültige Brandingdatei! Abbruch.");
					return CUtilImage::ScaleResult::resError;	
				}
			}

			branding.Load(fileBrandingTemp, typebranding);
		}

		// Transparenz
		if (!branding.AlphaIsValid()){
			branding.AlphaCreate();
		}
		branding.AlphaSetMax(255-(int)(nBrandingTransparency * 255. / 100.));
		
		/* Branding positionieren */
		int offsetX = 0; // Links unten
		int offsetY = 0;
		{
			int iw = imout.GetWidth();
			int ih = imout.GetHeight();
			int bw = branding.GetWidth();
			int bh = branding.GetHeight();
			switch (brandingPosition) {
				case Position::topleft:
					offsetX = 0;
					offsetY = -ih + bh;
					break;
				case Position::topcenter:
					offsetX = (int)ceil((iw - bw) / 2.) * -1;
					offsetY = -ih + bh;
					break;
				case Position::topright:
					offsetX = -iw + bw;
					offsetY = -ih + bh;
					break;
				case Position::middleleft:
					offsetX = 0;
					offsetY = (int)ceil((ih - bh) / 2.) * -1;
					break;
				case Position::middleright:
					offsetX = -iw + bw;
					offsetY = (int)ceil((ih - bh) / 2.) * -1;
					break;
				case Position::bottomleft:
					offsetX = 0;
					offsetY = 0;
					break;
				case Position::bottomcenter:
					offsetX = (int)ceil((iw - bw) / 2.) * -1;
					offsetY = 0;
					break;
				case Position::bottomright:
					offsetX = -iw + bw;
					offsetY = 0;
					break;
				//case Position::middlecenter:
				default: 
					offsetX = (int)ceil((iw - bw) / 2.) * -1;
					offsetY = (int)ceil((ih - bh) / 2.) * -1;
			}
		}

		// Branding durchführen
		imout.Mix(branding, CxImage::OpScreen, offsetX, offsetY, false);
		
	}
	
	if (typeout == CXIMAGE_FORMAT_GIF) {
		// TrueColor -> 8bit
		imout.DecreaseBpp(8, true);
	}

	{ // Ausgabe-Verzeichnis anlegen
		CParsedFilepath fp;
		CUtilImage::parseFilepath(fileOut, pDoc->m_shop.m_Catalog, fp);
		CFileFind ff;
		if (!ff.FindFile(fp.strPathtofile)) {
			// Versuche das Verzeichnis-Struktur anzulegen
			USES_CONVERSION;							// UTF8
			LPCWSTR utf8 = T2W(fp.strPathtofile);		// UTF8
			int res = SHCreateDirectory(NULL, utf8);
			if (res != ERROR_SUCCESS) {
				int j = 0;
			}
		}
	}


	// Ausgabedatei speichern
	if (!imout.Save(fileOut, typeout)) {
		DWORD dwErr = 0;
		CString strErrMsg = imout.GetLastError();
		CString strMsg = "Datei konnte nicht gespeichert werden!";

		//if (CUtil::GetLastError_AsString(dwErr, strErrMsg)) {
			strErrMsg.Remove('\r');
			strErrMsg.Replace("\n", " ");
			strErrMsg.TrimRight(" ");
			strMsg += " (" + strErrMsg + ")";
		//}

		if (pErrorsOut) pErrorsOut->AddTail(strMsg);
		else AfxMessageBox(strMsg);
		return CUtilImage::ScaleResult::resError;	
	}
	
	return res;
}

BOOL CUtilImage::cr2RGB(COLORREF crColor, BYTE& byteRedOut, BYTE& byteGreenOut, BYTE& byteBlueOut) {
	if ((int)crColor > -1) {
		byteRedOut		= (BYTE) (crColor & 0xFF); 
		byteGreenOut	= (BYTE) ((crColor >> 8) & 0xFF);
		byteBlueOut		= (BYTE) ((crColor >> 16) & 0xFF);
		return TRUE;
	}
	
	return FALSE;
}

BOOL CUtilImage::cr2RGB(COLORREF crColor, int& nRedOut, int& nGreenOut, int& nBlueOut) {
	if ((int)crColor > -1) {
		nRedOut		= crColor & 0x000000FF; 
		nGreenOut	= crColor & 0x0000FF00; nGreenOut >>= 8;
		nBlueOut	= crColor & 0x00FF0000; nBlueOut  >>= 16;
		return TRUE;
	}
	
	return FALSE;
}

CString CUtilImage::cr2HexCode(COLORREF crColor) {
	int r = 0;
	int g = 0;
	int b = 0;
	
	CString out = "";
	if (CUtilImage::cr2RGB(crColor, r, g, b)) {
		out.Format("%02x%02x%02x", r, g, b);
	}
	return out;
}