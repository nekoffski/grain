#pragma once

#include <kcore/Concepts.hh>
#include <kcore/Core.hh>
#include <kcore/Log.hh>
#include <kcore/Unwrap.hh>
#include <kcore/io/FileSystem.hh>

#include "Error.hh"

namespace grain {

using kc::unwrap;

namespace log = kc::log;

using kc::u16;
using kc::u32;
using kc::u64;
using kc::u8;

using kc::i16;
using kc::i32;
using kc::i64;
using kc::i8;

using kc::f32;
using kc::f64;

using kc::Byte;
using kc::Str;
using kc::Uuid;

using kc::Byte;
using kc::Path;

}  // namespace grain
