/*
    SPDX-FileCopyrightText: 2008 Unai Garro <ugarro@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef PDFCREATOR_H
#define PDFCREATOR_H

#include <KIO/ThumbnailCreator>

class PDFCreator : public KIO::ThumbnailCreator
{
public:
    PDFCreator(QObject *parent, const QVariantList &args);
    KIO::ThumbnailResult create(const KIO::ThumbnailRequest &request) override;
};

#endif
