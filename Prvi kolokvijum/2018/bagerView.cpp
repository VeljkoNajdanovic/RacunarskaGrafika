
// bagerView.cpp : implementation of the CbagerView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "bager.h"
#endif

#include "bagerDoc.h"
#include "bagerView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#define TORAD 3.14159 / 180.0f
#define TODEG 180.0f / 3014159

// CbagerView

IMPLEMENT_DYNCREATE(CbagerView, CView)

BEGIN_MESSAGE_MAP(CbagerView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CbagerView construction/destruction

CbagerView::CbagerView() noexcept
{
	// TODO: add construction code here
	viljuska = GetEnhMetaFile(CString("viljuska.emf"));
	bager = new DImage();
	bager->Load(CString("bager.png"));
	ruka1 = new DImage();
	ruka1->Load(CString("arm1.png"));
	ruka2 = new DImage();
	ruka2->Load(CString("arm2.png"));
	pozadina = new DImage();
	pozadina->Load(CString("pozadina.png"));
	ruka1Rot = ruka2Rot = viljuskaRot = levoDesno = 0;
	step = 10;

	ENHMETAHEADER hdr;
	GetEnhMetaFileHeader(viljuska, sizeof(hdr), &hdr);

	viljuskaRect = CRect(
		hdr.rclBounds.left,
		hdr.rclBounds.top,
		hdr.rclBounds.right,
		hdr.rclBounds.bottom
	);
}

CbagerView::~CbagerView()
{
	if (bager) delete bager;
	if (ruka1) delete ruka1;
	if (ruka2) delete ruka2;
	if (pozadina) delete pozadina;
	if (viljuska) delete viljuska;
	if (viljuskaRect) delete viljuskaRect;
}

BOOL CbagerView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CbagerView drawing

void CbagerView::OnDraw(CDC* pDC)
{
	CbagerDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
	CRect ekran;
	GetClientRect(&ekran);

	CDC* memDC = new CDC();
	memDC->CreateCompatibleDC(pDC);

	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, ekran.Width(), ekran.Height());
	CBitmap* oldBitmap = memDC->SelectObject(&bmp);

	int gm = memDC->SetGraphicsMode(GM_ADVANCED);
	XFORM staraForma;
	memDC->GetWorldTransform(&staraForma);


	DrawBackground(memDC);
	DrawExcavator(memDC);

	memDC->SetWorldTransform(&staraForma);
	memDC->SetGraphicsMode(gm);

	pDC->BitBlt(9, 9, ekran.Width(), ekran.Height(), memDC, 0, 0, SRCCOPY);

	memDC->SelectObject(oldBitmap);
	memDC->DeleteDC();
	delete memDC;
}


// CbagerView printing

BOOL CbagerView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CbagerView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CbagerView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CbagerView diagnostics

#ifdef _DEBUG
void CbagerView::AssertValid() const
{
	CView::AssertValid();
}

void CbagerView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

void CbagerView::Translate(CDC* pDC, float dX, float dY, bool rightMultiply)
{
	XFORM form;
	form.eDx = dX;
	form.eDy = dY;
	form.eM11 = 1;
	form.eM12 = 0;
	form.eM21 = 0;
	form.eM22 = 1;
	pDC->ModifyWorldTransform(&form, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CbagerView::Rotate(CDC* pDC, float angle, bool rightMultiply)
{
	float angle1 = angle * TORAD;
	XFORM form;
	form.eDx = 0;
	form.eDy = 0;
	form.eM11 = cos(angle1);
	form.eM12 = sin(angle1);
	form.eM21 = -sin(angle1);
	form.eM22 = cos(angle1);
	pDC->ModifyWorldTransform(&form, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CbagerView::Scale(CDC* pDC, float sX, float sY, bool rightMultiply)
{
	XFORM form;
	form.eDx = 0;
	form.eDy = 0;
	form.eM11 = sX;
	form.eM12 = 0;
	form.eM21 = 0;
	form.eM22 = sY;
	pDC->ModifyWorldTransform(&form, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CbagerView::DrawBackground(CDC* pDC)
{
	CRect ekran;
	GetClientRect(&ekran);

	int dx = (ekran.Width() - pozadina->Width()) / 2;
	int dy = ekran.Height() - pozadina->Height();

	CRect src(0, 0, pozadina->Width(), pozadina->Height());
	CRect dst(dx, dy, ekran.Width() - dx, ekran.Height());

	pozadina->Draw(pDC, src, dst);
}

void CbagerView::DrawImgTransparent(CDC* pDC, DImage* pImage)
{
	BYTE* bits = pImage->GetDIBBits();
	COLORREF color = RGB(bits[2], bits[1], bits[0]);
	CRect rect(0, 0, pImage->Width(), pImage->Height());

	pImage->DrawTransparent(pDC, rect, rect, color);
}

void CbagerView::DrawBody(CDC* pDC)
{
	CRect ekran;
	GetClientRect(&ekran);
	Translate(pDC, ekran.Width() - bager->Width(), ekran.Height() - bager->Height(), false);
	Translate(pDC, levoDesno, 0, false);
	DrawImgTransparent(pDC, bager);

	Translate(pDC, 0, bager->Height() / 3*2, false);
	Rotate(pDC, -90, false);
}

void CbagerView::DrawArm1(CDC* pDC)
{
	Translate(pDC, 58, 61, false);
	Rotate(pDC, ruka1Rot, false);
	Translate(pDC, -58, -61, false);

	DrawImgTransparent(pDC, ruka1);

	Translate(pDC, 309, 61, false);
	Rotate(pDC, -90, false);
}

void CbagerView::DrawArm2(CDC* pDC)
{
	Rotate(pDC, ruka2Rot, false);
	Translate(pDC, -36, -40, false);
	DrawImgTransparent(pDC, ruka2);

	Translate(pDC, 272, 40, false);
	Rotate(pDC, -90, false);
}
void CbagerView::DrawFork(CDC* pDC)
{
	Rotate(pDC, viljuskaRot, false);
	Translate(pDC, -14, -20, false);
	Scale(pDC, 2.5, 2.5, false);
	pDC->PlayMetaFile(viljuska, viljuskaRect);
}
void CbagerView::DrawExcavator(CDC* pDC)
{
	DrawBody(pDC);
	DrawArm1(pDC);
	DrawArm2(pDC);
	DrawFork(pDC);
}



CbagerDoc* CbagerView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CbagerDoc)));
	return (CbagerDoc*)m_pDocument;
}
#endif //_DEBUG


// CbagerView message handlers


BOOL CbagerView::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return TRUE;
}


void CbagerView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == '1')
		ruka1Rot -= step;
	if (nChar == '2')
		ruka1Rot += step;
	if (nChar == '3')
		ruka2Rot -= step;
	if (nChar == '4')
		ruka2Rot += step;
	if (nChar == '5')
		viljuskaRot -= step;
	if (nChar == '6')
		viljuskaRot += step;
	if (nChar == 'A' || nChar == 'a')
		levoDesno -= 10;
	if (nChar == 'S' || nChar == 's')
		levoDesno += 10;
	Invalidate();
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
