/*****************************************************************************
** QNapi
** Copyright (C) 2008-2017 Piotr Krzemiński <pio.krzeminski@gmail.com>
** Copyright (C) 2026 Mikołaj Stańczak <6730023+MikoWhy91@users.noreply.github.com>
**
** This program is free software; you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation; either version 2 of the License, or
** (at your option) any later version.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
*****************************************************************************/

#ifndef __QNAPI__H__
#define __QNAPI__H__

#include "config/qnapiconfig.h"
#include "engines/subtitledownloadengine.h"
#include "engines/subtitledownloadenginesregistry.h"
#include "subtitleinfo.h"

#include <Maybe.h>
#include <QList>
#include <QSharedPointer>
#include <QString>
#include <QStringList>

class QNapi {
 public:
  QNapi(const QNapiConfig& config,
        const Maybe<QString>& specificEngine = nothing());
  // uses the given engines instead of creating them from the config
  QNapi(const QNapiConfig& config,
        const QList<QSharedPointer<SubtitleDownloadEngine>>& engines);
  ~QNapi();

  bool checkP7ZipPath();
  bool checkTmpPath();
  bool ppEnabled();

  void setMoviePath(QString path);
  QString moviePath();
  bool checkWritePermissions();

  void clearSubtitlesList();
  void checksum();
  // true only if an engine found subtitles that may be downloaded without
  // asking (not SUBTITLE_BAD); see hasAnySubtitles() for the rest
  bool lookForSubtitles(QString lang, QString engine = "");
  QList<SubtitleInfo> listSubtitles();

  bool needToShowList();
  int bestIdx();

  bool download(int i);
  bool unpack(int i);
  bool matchSubtitles();
  void postProcessSubtitles() const;

  void cleanup();
  QString error();
  // returns engine-reported errors collected since the last call, deduplicated
  QStringList takeEngineErrors();
  // informational engine messages after a successful download
  QStringList takeEngineNotices();
  // true if any engine has results, including ones marked SUBTITLE_BAD
  bool hasAnySubtitles() const;

  QStringList listLoadedEngines() const;

 private:
  QSharedPointer<SubtitleDownloadEngine> engineByName(QString name) const;
  bool hasAcceptableSubtitles(
      const QSharedPointer<SubtitleDownloadEngine>& e) const;
  void collectEngineError(const QSharedPointer<SubtitleDownloadEngine>& e,
                          QStringList& target);

  QString movie;
  QString errorMsg;
  QStringList engineErrors;
  QStringList engineNotices;
  QList<QSharedPointer<SubtitleDownloadEngine>> enginesList;
  QList<SubtitleInfo> subtitlesList;
  QSharedPointer<SubtitleDownloadEngine> currentEngine;
  // language of the most recently downloaded subtitles
  QString currentLang;

  // najlepszy indeks napisow
  int theBestIdx;

  const QSharedPointer<const SubtitleDownloadEnginesRegistry> enginesRegistry;
  const QNapiConfig config;
};

#endif  // __QNAPI__H__
