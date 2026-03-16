
// AplikacijaView.cpp : implementation of the CAplikacijaView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "Aplikacija.h"
#endif

#include "AplikacijaDoc.h"
#include "AplikacijaView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#define TO_RAD(x) (x*3.14159/180) //za konverziju stepena u radijane
#endif


// CAplikacijaView

IMPLEMENT_DYNCREATE(CAplikacijaView, CView)

BEGIN_MESSAGE_MAP(CAplikacijaView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CAplikacijaView construction/destruction



BOOL CAplikacijaView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CAplikacijaView drawing

CAplikacijaView::CAplikacijaView() noexcept
{
	showGrid = false;
	angle1 = 0;// rotira ceo kaktus
	angle2 = 0;// rotira samo oznacene (svetle) delove
}

void CAplikacijaView::OnDraw(CDC* pDC)
{
	CAplikacijaDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
	//int gridCells = 20;
	//int gridHeight = 500;
	//int gridWidth = 500;
	//int cellSize = gridWidth / gridCells;


	//CPen bluePen(PS_SOLID, 1, RGB(86, 216, 252));
	//CBrush blueBrush(RGB(86, 216, 252));

	//CPen* oldpen = pDC->SelectObject(&bluePen);
	//CBrush* oldbrush = pDC->SelectObject(&blueBrush);

	//pDC->Rectangle(0, 0, 500, 500);

	//pDC->SelectObject(oldpen);
	//pDC->SelectObject(oldbrush);

	//CPoint tacke[4];
	//CPoint tacke2[4];
	//tacke[0] = CPoint(8 * cellSize + 10, gridHeight);
	//tacke[1] = CPoint(gridWidth - 8 * cellSize - 10, gridHeight);
	//tacke[2] = CPoint(gridWidth - 8 * cellSize, gridHeight - 2 * cellSize);
	//tacke[3] = CPoint(8 * cellSize, gridHeight - 2 * cellSize);
	//tacke2[0] = CPoint(7 * cellSize + 15, gridHeight - 2 * cellSize);
	//tacke2[1] = CPoint(7 * cellSize + 15, gridHeight - 2 * cellSize - 20);
	//tacke2[2] = CPoint(gridWidth - (7 * cellSize + 15), gridHeight - 2 * cellSize - 20);
	//tacke2[3] = CPoint(gridWidth - (7 * cellSize + 15), gridHeight - 2 * cellSize);

	//CPen blackPen(PS_SOLID, 1, RGB(0, 0, 0));
	//oldpen = pDC->SelectObject(&blackPen);
	//CBrush brownBrush(RGB(189, 102, 55));
	//oldbrush = pDC->SelectObject(&brownBrush);

	//pDC->Polygon(tacke, 4);
	//pDC->Polygon(tacke2, 4);

	//pDC->SelectObject(oldpen);
	//pDC->SelectObject(oldbrush);

	//////////////////////////////////////////
	//if (m_showGrid)
	//{
	//	CPen gridPen(PS_SOLID, 1, RGB(220, 220, 220));
	//	CPen* oldPen = pDC->SelectObject(&gridPen);

	//	for (int i = 0; i <= gridCells; i++)
	//	{
	//		int x = i * cellSize;
	//		pDC->MoveTo(x, 0);
	//		pDC->LineTo(x, gridHeight);
	//	}
	//	for (int i = 0; i <= gridCells; i++)
	//	{
	//		int y = i * cellSize;
	//		pDC->MoveTo(0, y);
	//		pDC->LineTo(gridWidth, y);
	//	}
	//	pDC->SelectObject(oldPen);
	//}
	////pDC->SelectObject(oldPen);
	//pDC->SelectObject(oldbrush);
	CBrush* backgroundBrush = new CBrush(RGB(135, 206, 235));
	CPen* gridPen = new CPen(PS_SOLID, 1, RGB(210, 237, 247));
	CPen* startPen = new CPen(PS_SOLID, 1, RGB(255, 255, 255));

	CBrush* oldBrush = pDC->SelectObject(backgroundBrush);
	CPen* oldPen = pDC->SelectObject(startPen);

	pDC->Rectangle(0, 0, 500, 500); // grid 500, 500


	DrawFigure(pDC); //pozivam fju za crtanje kaktusa
	DrawPot(pDC); //za crtanje saksije

	//za grid deo
	if (showGrid) {
		pDC->SelectObject(gridPen);

		for (int i = 25; i < 500; i += 25)
		{
			pDC->MoveTo(0, i);
			pDC->LineTo(500, i);

			pDC->MoveTo(i, 0);
			pDC->LineTo(i, 500);
		}
	}

	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);

	gridPen->DeleteObject();
	startPen->DeleteObject();
	backgroundBrush->DeleteObject();
}

void CAplikacijaView::Translate(CDC* pDC, float dX, float dY, bool rightMultiply)
{
	// pomera koordinatni sistem
	// npr Translate(10, 0) pomera koordinatni sistem za 10 jedinica u levo, ako je desno mnozenje

	XFORM xForm{};
	xForm.eM11 = 1.0;
	xForm.eM12 = 0.0;
	xForm.eM21 = 0.0;
	xForm.eM22 = 1.0;
	xForm.eDx = dX;
	xForm.eDy = dY; 

	pDC->ModifyWorldTransform(&xForm, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CAplikacijaView::Scale(CDC* pDC, float sX, float sY, bool rightMultiply)
{
	//skalira koordinatni sistem
	XFORM xForm{};
	xForm.eM11 = sX;
	xForm.eM12 = 0.0;
	xForm.eM21 = 0.0;
	xForm.eM22 = sY;
	xForm.eDx = 0.0;
	xForm.eDy = 0.0;

	pDC->ModifyWorldTransform(&xForm, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CAplikacijaView::Rotate(CDC* pDC, float angle, bool rightMultiply)
{
	//rotira koordinatni sistem oko trenutnog 0, 0, ne oko centra objekta
	XFORM xForm{};
	xForm.eM11 = cos(angle);
	xForm.eM12 = sin(angle);
	xForm.eM21 = -sin(angle);
	xForm.eM22 = cos(angle);
	xForm.eDx = 0.0;
	xForm.eDy = 0.0;

	pDC->ModifyWorldTransform(&xForm, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CAplikacijaView::DrawFigure(CDC* pDC)
{
	/*HENHMETAFILE lightPart = GetEnhMetaFile(_T("D:\faks\VII\racunarska grafika\lab2\cactus_part_light.emf"));
	HENHMETAFILE darkPart = GetEnhMetaFile(_T("D:\faks\VII\racunarska grafika\lab2\cactus_part.emf"));*/

	HENHMETAFILE lightPart = GetEnhMetaFile(_T("cactus_part_light.emf"));
	HENHMETAFILE darkPart = GetEnhMetaFile(_T("cactus_part.emf"));
	if (lightPart == NULL || darkPart == NULL)  AfxMessageBox(_T("Greska pri ucitavanju emf datoteka."));

	//postavljam graficki mod na advanced
	int prevMode = pDC->SetGraphicsMode(GM_ADVANCED); //mod za koriscenje transformacija

	/*CactusPart(pDC, &lightPart, 250, 389, 60, 75, angle1, 0);
	CactusPart(pDC, &lightPart, 304, 262, 40, 75, angle1, 0, angle2);
	CactusPart(pDC, &darkPart, 198, 183, 60, 75, angle1, 0);
	CactusPart(pDC, &darkPart, 198, 259, 40, 75, angle1, 0);
	CactusPart(pDC, &darkPart, 275, 325, 20, 75, angle1, 45);
	CactusPart(pDC, &darkPart, 250, 312, 20, 75, angle1, 0);
	CactusPart(pDC, &darkPart, 225, 325, 20, 75, angle1, -45);
	CactusPart(pDC, &darkPart, 163, 300, 40, 75, angle1, -90);
	CactusPart(pDC, &darkPart, 344, 300, 40, 75, angle1, 90);
	CactusPart(pDC, &darkPart, 408, 271, 40, 75, angle1, 45);
	CactusPart(pDC, &darkPart, 408, 324, 40, 75, angle1, 135);*/
	// (CDC* pDC, HENHMETAFILE* texture, int x, int y, int width, int height, int angleCenterRot, int angleSelfRot, int angle)
	CactusPart(pDC, &darkPart, 387, 250, 60, 75, 0, 90);
	CactusPart(pDC, &darkPart, 325, 275, 20, 75, 0, 45);
	CactusPart(pDC, &darkPart, 269, 329, 60, 75, 0, 45);
	CactusPart(pDC, &darkPart, 313, 250, 20, 75, 0, 90);

	CactusPart(pDC, &lightPart, 325, 225, 20, 75, angle1, 135);
	CactusPart(pDC, &darkPart, 297, 162, 20, 75, angle1, 0);
	CactusPart(pDC, &darkPart, 297, 83, 20, 75, angle1, 0);
	CactusPart(pDC, &darkPart, 257, 197, 20, 75, angle1, 90);
	CactusPart(pDC, &darkPart, 270, 172, 20, 75, angle1, 135);
	CactusPart(pDC, &darkPart, 323, 93, 20, 75, angle1, 45);
	CactusPart(pDC, &lightPart, 274, 94, 20, 75, angle1, 135, angle2);
	//CactusPart(pDC, &lightPart, 323, 93, 20, 75, angle1, 45, angle2);
	/*RootPart(pDC, 250, 350, angle1);
	RootPart(pDC, 200, 300, angle1);
	RootPart(pDC, 199, 223, angle1);
	RootPart(pDC, 305, 300, angle1);
	RootPart(pDC, 380, 300, angle1);
	RootPart(pDC, 250, 425, angle1);*/
	RootPart(pDC, 425, 250, 0);
	RootPart(pDC, 350, 250, angle1);
	RootPart(pDC, 297, 303, 0);
	RootPart(pDC, 297, 197, angle1);
	RootPart(pDC, 297, 122, angle1);

	pDC->SetGraphicsMode(prevMode);
}

void CAplikacijaView::DrawPot(CDC* pDC)
{
	POINT points[8] = {
		CPoint(499, 211),
		CPoint(450, 200),
		CPoint(450, 191),
		CPoint(430, 191),
		CPoint(430, 309),
		CPoint(450, 309),
		CPoint(450, 300),
		CPoint(499, 286)
	};
	/*POINT points[8] = {
		CPoint(191, 432),
		CPoint(312, 432),
		CPoint(312, 450),
		CPoint(302, 450),
		CPoint(292, 499),
		CPoint(211, 499),
		CPoint(201, 450),
		CPoint(191, 450)
	};*/

	CBrush* colorPot = new CBrush(RGB(222, 148, 0));
	CPen* penPot = new CPen(PS_SOLID, 1, RGB(144, 125, 58));

	CBrush* oldBrush = pDC->SelectObject(colorPot);
	CPen* oldPen = pDC->SelectObject(penPot);

	pDC->Polygon(points, 8);

	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);

	colorPot->DeleteObject();
	penPot->DeleteObject();
}

void CAplikacijaView::CactusPart(CDC* pDC, HENHMETAFILE* texture, int x, int y, int width, int height, int angleCenterRot, int angleSelfRot, int angle)
{
	XFORM xFormOld;

	//cuvam trenutnu transformaciju kako bi je kasnije vratila
	pDC->GetWorldTransform(&xFormOld);

	//radim bitsko pomeranje za jednu poziciju da bi se segment vrteo oko donje tacke a ne centra
	width >>= 1;
	height >>= 1;

	//rotiram deo kaktusa oko sopstvene ose za ugao selfrot, ovde ni jedan translate jos nije povezan, nalazi se u 0 0
	Rotate(pDC, TO_RAD(angleSelfRot), true);

	//ako imamo dodatnu rotaciju
	if (angle != 0) {
		//Translate(pDC, -width, 0, true);
		Translate(pDC, -width, -height, true); //transliram segmet navise za -visinu pomerajuci koord sistem tako da rotacija utice na gornji deo 
		Rotate(pDC, TO_RAD(angle), true); //rotacija
		Translate(pDC, width, height, true); //vracanje na pocetnu poziciju
		//Translate(pDC, width, 0, true);
	}
	// 250 389
	Translate(pDC, x - 350, y - 250, true); // translira koord sistem do pozicije x,y gde ce deo da bude nacrtan
	Rotate(pDC, TO_RAD(angleCenterRot), true); //rotacija oko centra kaktusa
	Translate(pDC, 350, 250, true); //povratak na pocetak

	//iscrtavanje teksture segmenta
	pDC->PlayMetaFile(*texture, CRect(-width, -height, width, height));
	pDC->SetWorldTransform(&xFormOld); //vracamo stanje prethodno sacuvano
}

void CAplikacijaView::RootPart(CDC* pDC, int x, int y, int angleCenterRot)
{
	XFORM xFormOld;
	pDC->GetWorldTransform(&xFormOld); // svaka jedna grana kaktusa dobije svoj lokalni koordinatni sistem, ne utice na sledecu

	CBrush brush(RGB(0, 204, 0));
	CBrush* oldBrush = pDC->SelectObject(&brush);
	CPen pen(PS_SOLID, 1, RGB(0, 0, 0));
	CPen* oldPen = pDC->SelectObject(&pen);

	Translate(pDC, x - 350, y - 250, true);
	Rotate(pDC, TO_RAD(angleCenterRot), true);
	Translate(pDC, 350, 250, true);
	pDC->Ellipse(-10, -10, 10, 10);

	pDC->SelectObject(oldBrush);
	pDC->SelectObject(oldPen);

	pDC->SetWorldTransform(&xFormOld);
}


// CAplikacijaView printing

BOOL CAplikacijaView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CAplikacijaView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CAplikacijaView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CAplikacijaView diagnostics

#ifdef _DEBUG
CAplikacijaView::~CAplikacijaView()
{
}
void CAplikacijaView::AssertValid() const
{
	CView::AssertValid();
}

void CAplikacijaView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CAplikacijaDoc* CAplikacijaView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CAplikacijaDoc)));
	return (CAplikacijaDoc*)m_pDocument;
}
#endif //_DEBUG


// CAplikacijaView message handlers


void CAplikacijaView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default

	CView::OnKeyDown(nChar, nRepCnt, nFlags);
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
	switch (nChar)
	{
	case VK_SPACE:
		showGrid = !showGrid; break;
	case 'A':
		angle1 -= 6;
		break;
	case 'D':
		angle1 += 6;
		break;
	case VK_LEFT:  
		angle2 -= 6;
		break;
	case VK_RIGHT: 
		angle2 += 6;
		break;
	default:
		return;
	}

	Invalidate();
}
