/*
    SPDX-FileCopyrightText: 2008 Unai Garro <ugarro@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "pdfcreator.h"

#include <KPluginFactory>
#include <QImage>
#include <poppler-qt6.h>

K_PLUGIN_CLASS_WITH_JSON(PDFCreator, "pdfthumbnail.json")

PDFCreator::PDFCreator(QObject *parent, const QVariantList &args)
    : KIO::ThumbnailCreator(parent, args)
{
}

KIO::ThumbnailResult PDFCreator::create(const KIO::ThumbnailRequest &request)
{
    std::unique_ptr<Poppler::Document> document(Poppler::Document::load(request.url().toLocalFile()));
    if (!document || document->isLocked()) {
        return KIO::ThumbnailResult::fail();
    }

    std::unique_ptr<Poppler::Page> pdfPage(document->page(0));
    if (!pdfPage) {
        return KIO::ThumbnailResult::fail();
    }

    const QImage image = pdfPage->renderToImage();
    if (image.isNull()) {
        return KIO::ThumbnailResult::fail();
    }

    return KIO::ThumbnailResult::pass(image.scaled(request.targetSize(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

#include "pdfcreator.moc"
