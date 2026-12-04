// Copyright 2014-2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv2 or any later version
// Refer to the misc/licenses/gplv2.txt file included.

#include "common/scm_rev.h"

#define GIT_REV      "52005cf1f0f7fcc5d035b49ac288158daec33ea8"
#define GIT_BRANCH   "master"
#define GIT_DESC     "52005cf1f"
#define BUILD_NAME   ""
#define BUILD_DATE   "2026-12-04T06:00:42Z"
#define BUILD_VERSION "0"
#define BUILD_FULLNAME "52005cf"
#define BUILD_VARIANT ""
#define SHADER_CACHE_VERSION "bbd87029f492b544ec15b159f8139e60"

namespace Common {

const char g_scm_rev[]      = GIT_REV;
const char g_scm_branch[]   = GIT_BRANCH;
const char g_scm_desc[]     = GIT_DESC;
const char g_build_name[]   = BUILD_NAME;
const char g_build_date[]   = BUILD_DATE;
const char g_build_fullname[] = BUILD_FULLNAME;
const char g_build_version[]  = BUILD_VERSION;
const char g_build_variant[]  = BUILD_VARIANT;
const char g_shader_cache_version[] = SHADER_CACHE_VERSION;

} // namespace

