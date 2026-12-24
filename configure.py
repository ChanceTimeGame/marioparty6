#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GP6E01",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--no-asm",
    action="store_true",
    help="don't incorporate .s files from asm directory",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.debug = args.debug
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
if not is_windows():
    config.wrapper = args.wrapper
if args.no_asm:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-1"
config.compilers_tag = "20240706"
config.dtk_tag = "v0.9.2"
config.sjiswrap_tag = "v1.1.1"
config.wibo_tag = "0.6.11"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym version={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
    # "-listclosure", # Uncomment for Wii linkers
]
# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    # "-W all",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    f"-i build/{config.version}/include",
    "-DMUSY_TARGET=MUSY_TARGET_DOLPHIN",
    f"-DVERSION={version_num}",
]

# Debug flags
if config.debug:
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-O0,p",
    "-char unsigned",
    "-fp_contract off",
    "-sdata 0",
    "-sdata2 0",
    "-pool off",
]

# Game flags
cflags_game = [
    *cflags_base,
    "-O0,p",
    "-char unsigned",
    "-fp_contract off",
]

# Zlib flags
cflags_zlib = [
    *cflags_base,
    "-O0,p",
    "-fp_contract off",
]


# Game flags
cflags_libhu = [
    *cflags_base,
    "-O0,p",
    "-char unsigned",
    "-fp_contract off",
]

# Game flags
cflags_msm = [
    *cflags_base,
]


# Mic SDK flags
cflags_dolphin = [
    *cflags_base,
]

cflags_thp = [
    *cflags_base,
]


# Mic SDK flags
cflags_sdk_mic = [
    *cflags_base,
]

# Game Speech SDK flags
cflags_gssdk = [
    *cflags_base,
]

config.linker_version = "GC/2.6"
config.rel_strip_partial = False
config.rel_empty_file = "REL/empty.c"

# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_dolphin,
        "host": False,
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "host": True,
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching

config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "host": False,
        "objects": [
            Object(NonMatching, "Runtime.PPCEABI.H/runtime.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
        ],
    },
    {
        "lib": "Game",
        "mw_version": config.linker_version,
        "cflags": cflags_game,
        "host": False,
        "objects": [
            Object(Matching, "game/main.c"),
            Object(Matching, "game/pad.c"),
            Object(Matching, "game/dvd.c"),
            Object(Matching, "game/data.c"),
            Object(Matching, "game/decode.c"),
            Object(Matching, "game/font.c"),
            Object(Matching, "game/init.c"),
            Object(Matching, "game/jmp.c"),
            Object(Matching, "game/malloc.c"),
            Object(Matching, "game/memory.c"),
            Object(Matching, "game/printfunc.c"),
            Object(Matching, "game/process.c"),
            Object(Matching, "game/sprman.c"),
            Object(Matching, "game/sprput.c"),
            Object(Matching, "game/hsfload.c"),
            Object(Equivalent, "game/hsfdraw.c"),
            Object(Matching, "game/hsfman.c"),
            Object(Matching, "game/hsfmotion.c"),
            Object(Matching, "game/hsfanim.c"),
            Object(Matching, "game/hsfex.c"),
            Object(Matching, "game/perf.c"),
            Object(Matching, "game/objmain.c"),
            Object(Matching, "game/fault.c"),
            Object(Matching, "game/gamework.c"),
            Object(Matching, "game/objsysobj.c"),
            Object(Matching, "game/objdll.c"),
            Object(Matching, "game/frand.c"),
            Object(Matching, "game/audio.c"),
            Object(Matching, "game/EnvelopeExec.c"),
            Object(Matching, "game/gamemes.c"),
            Object(Matching, "game/esprite.c"),
            Object(Matching, "game/ovllist.c"),
            Object(Matching, "game/ClusterExec.c"),
            Object(Matching, "game/ShapeExec.c"),
            Object(Matching, "game/wipe.c"),
            Object(Matching, "game/window.c"),
            Object(Matching, "game/card.c"),
            Object(Matching, "game/armem.c"),
            Object(Matching, "game/charman.c"),
            Object(Matching, "game/mapspace.c"),
            Object(Matching, "game/THPSimple.c"),
            Object(Matching, "game/THPDraw.c"),
            Object(Matching, "game/thpmain.c"),
            Object(Matching, "game/mgdata.c"),
            Object(Matching, "game/objsub.c"),
            Object(Matching, "game/flag.c"),
            Object(Matching, "game/saveload.c"),
            Object(Matching, "game/sreset.c"),
            Object(Matching, "game/mgtimer.c"),
            Object(Matching, "game/mgscore.c"),
            Object(Matching, "game/seqman.c"),
            Object(NonMatching, "game/colman.c"),
            Object(Matching, "game/actman.c"),
            Object(Matching, "game/mggamemes.c"),
            Object(Matching, "game/mic.c"),
            Object(Matching, "game/code_80146BA0.c"),
            Object(Matching, "game/kerent.c"),
        ],
    },
    DolphinLib(
        "base",
        [
            Object(NonMatching, "dolphin/base/PPCArch.c"),
        ],
    ),
    DolphinLib(
        "os",
        [
            Object(NonMatching, "dolphin/os/OS.c"),
            Object(NonMatching, "dolphin/os/OSAlarm.c"),
            Object(NonMatching, "dolphin/os/OSAlloc.c"),
            Object(NonMatching, "dolphin/os/OSArena.c"),
            Object(NonMatching, "dolphin/os/OSAudioSystem.c"),
            Object(NonMatching, "dolphin/os/OSCache.c"),
            Object(NonMatching, "dolphin/os/OSContext.c"),
            Object(NonMatching, "dolphin/os/OSError.c"),
            Object(NonMatching, "dolphin/os/OSExec.c"),
            Object(NonMatching, "dolphin/os/OSFont.c"),
            Object(NonMatching, "dolphin/os/OSInterrupt.c"),
            Object(NonMatching, "dolphin/os/OSLink.c"),
            Object(NonMatching, "dolphin/os/OSMessage.c"),
            Object(NonMatching, "dolphin/os/OSMemory.c"),
            Object(NonMatching, "dolphin/os/OSMutex.c"),
            Object(NonMatching, "dolphin/os/OSReboot.c"),
            Object(NonMatching, "dolphin/os/OSReset.c"),
            Object(NonMatching, "dolphin/os/OSResetSW.c"),
            Object(NonMatching, "dolphin/os/OSRtc.c"),
            Object(NonMatching, "dolphin/os/OSSemaphore.c"),
            Object(NonMatching, "dolphin/os/OSStopwatch.c"),
            Object(NonMatching, "dolphin/os/OSSync.c"),
            Object(NonMatching, "dolphin/os/OSThread.c"),
            Object(NonMatching, "dolphin/os/OSTime.c"),
            Object(NonMatching, "dolphin/os/__start.c"),
            Object(NonMatching, "dolphin/os/__ppc_eabi_init.c"),
        ],
    ),
    DolphinLib(
        "db",
        [
            Object(NonMatching, "dolphin/db/db.c"),
        ],
    ),
    DolphinLib(
        "mtx",
        [
            Object(NonMatching, "dolphin/mtx/mtx.c"),
            Object(NonMatching, "dolphin/mtx/mtxvec.c"),
            Object(NonMatching, "dolphin/mtx/mtx44.c"),
            Object(NonMatching, "dolphin/mtx/mtx44vec.c"),
            Object(NonMatching, "dolphin/mtx/vec.c"),
            Object(NonMatching, "dolphin/mtx/quat.c"),
            Object(NonMatching, "dolphin/mtx/psmtx.c"),
        ],
    ),
    DolphinLib(
        "dvd",
        [
            Object(NonMatching, "dolphin/dvd/dvdlow.c"),
            Object(NonMatching, "dolphin/dvd/dvdfs.c"),
            Object(NonMatching, "dolphin/dvd/dvd.c"),
            Object(NonMatching, "dolphin/dvd/dvdqueue.c"),
            Object(NonMatching, "dolphin/dvd/dvderror.c"),
            Object(NonMatching, "dolphin/dvd/dvdidutils.c"),
            Object(NonMatching, "dolphin/dvd/dvdFatal.c"),
            Object(NonMatching, "dolphin/dvd/fstload.c"),
        ],
    ),
    DolphinLib(
        "vi",
        [
            Object(NonMatching, "dolphin/vi/vi.c"),
        ],
    ),
    DolphinLib(
        "demo",
        [
            Object(NonMatching, "dolphin/demo/DEMOInit.c"),
            Object(NonMatching, "dolphin/demo/DEMOFont.c"),
            Object(NonMatching, "dolphin/demo/DEMOPuts.c"),
            Object(NonMatching, "dolphin/demo/DEMOStats.c"),
        ],
    ),
    DolphinLib(
        "pad",
        [
            Object(NonMatching, "dolphin/pad/Padclamp.c"),
            Object(NonMatching, "dolphin/pad/Pad.c"),
        ],
    ),
    DolphinLib(
        "ai",
        [
            Object(NonMatching, "dolphin/ai/ai.c"),
        ],
    ),
    DolphinLib(
        "ar",
        [
            Object(NonMatching, "dolphin/ar/ar.c"),
            Object(NonMatching, "dolphin/ar/arq.c"),
        ],
    ),
    DolphinLib(
        "dsp",
        [
            Object(NonMatching, "dolphin/dsp/dsp.c"),
            Object(NonMatching, "dolphin/dsp/dsp_debug.c"),
            Object(NonMatching, "dolphin/dsp/dsp_task.c"),
        ],
    ),
    DolphinLib(
        "gx",
        [
            Object(NonMatching, "dolphin/gx/GXInit.c"),
            Object(NonMatching, "dolphin/gx/GXFifo.c"),
            Object(NonMatching, "dolphin/gx/GXAttr.c"),
            Object(NonMatching, "dolphin/gx/GXMisc.c"),
            Object(NonMatching, "dolphin/gx/GXGeometry.c"),
            Object(NonMatching, "dolphin/gx/GXFrameBuf.c"),
            Object(NonMatching, "dolphin/gx/GXLight.c"),
            Object(NonMatching, "dolphin/gx/GXTexture.c"),
            Object(NonMatching, "dolphin/gx/GXBump.c"),
            Object(NonMatching, "dolphin/gx/GXTev.c"),
            Object(NonMatching, "dolphin/gx/GXPixel.c"),
            Object(NonMatching, "dolphin/gx/GXDraw.c"),
            Object(NonMatching, "dolphin/gx/GXDisplayList.c"),
            Object(NonMatching, "dolphin/gx/GXTransform.c"),
            Object(NonMatching, "dolphin/gx/GXPerf.c"),
        ],
    ),
    DolphinLib(
        "card",
        [
            Object(NonMatching, "dolphin/card/CARDBios.c"),
            Object(NonMatching, "dolphin/card/CARDUnlock.c"),
            Object(NonMatching, "dolphin/card/CARDRdwr.c"),
            Object(NonMatching, "dolphin/card/CARDBlock.c"),
            Object(NonMatching, "dolphin/card/CARDDir.c"),
            Object(NonMatching, "dolphin/card/CARDCheck.c"),
            Object(NonMatching, "dolphin/card/CARDMount.c"),
            Object(NonMatching, "dolphin/card/CARDFormat.c"),
            Object(NonMatching, "dolphin/card/CARDOpen.c"),
            Object(NonMatching, "dolphin/card/CARDCreate.c"),
            Object(NonMatching, "dolphin/card/CARDRead.c"),
            Object(NonMatching, "dolphin/card/CARDWrite.c"),
            Object(NonMatching, "dolphin/card/CARDDelete.c"),
            Object(NonMatching, "dolphin/card/CARDStat.c"),
            Object(NonMatching, "dolphin/card/CARDNet.c"),
        ],
    ),
    DolphinLib(
        "exi",
        [
            Object(NonMatching, "dolphin/exi/EXIBios.c"),
            Object(NonMatching, "dolphin/exi/EXIUart.c"),
        ],
    ),
    DolphinLib(
        "si",
        [
            Object(NonMatching, "dolphin/si/SIBios.c"),
            Object(NonMatching, "dolphin/si/SISamplingRate.c"),
        ],
    ),
    {
        "lib": "thp",
        "mw_version": "GC/1.2.5",
        "cflags": cflags_thp,
        "host": False,
        "objects": [
            Object(NonMatching, "dolphin/thp/THPDec.c"),
            Object(NonMatching, "dolphin/thp/THPAudio.c"),
        ],
    },
    {
        "lib": "sdk_mic",
        "mw_version": config.linker_version,
        "cflags": cflags_sdk_mic,
        "host": False,
        "objects": [
            Object(NonMatching, "dolphin/mic/mic.c"),
            Object(NonMatching, "dolphin/mic/m2s.c"),
        ],
    },
    {
        "lib": "gssdk",
        "mw_version": config.linker_version,
        "cflags": cflags_gssdk,
        "host": False,
        "objects": [
            Object(NonMatching, "gssdk_lib/gsapi/sid/sid.c"),
            Object(NonMatching, "gssdk_lib/gsapi/callbacks.c"),
            Object(NonMatching, "gssdk_lib/gsapi/ctxfuncs.c"),
            Object(NonMatching, "gssdk_lib/gsapi/extaudio.c"),
            Object(NonMatching, "gssdk_lib/gsapi/gsapi.c"),
            Object(NonMatching, "gssdk_lib/gsapi/mathusage.c"),
            Object(NonMatching, "gssdk_lib/gsapi/wrddata.c"),
            Object(NonMatching, "gssdk_lib/asrpho/asrspi.c"),
            Object(NonMatching, "gssdk_lib/asrpho/rec1600/convert.c"),
            Object(NonMatching, "gssdk_lib/asrpho/rec1600/creasp.c"),
            Object(NonMatching, "gssdk_lib/asrpho/rec1600/creaspch.c"),
            Object(NonMatching, "gssdk_lib/asrpho/rec1600/creaspt.c"),
            Object(NonMatching, "gssdk_lib/asrpho/rec1600/creatree.c"),
            Object(NonMatching, "gssdk_lib/asrpho/rec1600/crsptrch.c"),
            Object(NonMatching, "gssdk_lib/asrpho/rec1600/ctrl.c"),
            Object(NonMatching, "gssdk_lib/asrpho/rec1600/initial.c"),
            Object(NonMatching, "gssdk_lib/asrpho/rec1600/spi1600.c"),
            Object(NonMatching, "gssdk_lib/asrpho/rec1600/train.c"),
            Object(NonMatching, "gssdk_lib/asrpho/rec1600/userword.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/delaybl.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/dpgenuw.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/dpscruw.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/exev_dp.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/fft_maye.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/fftmod.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/isoword.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/nbestdp.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/pitchdp.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/pitchwin.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/stacker.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/undersam.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/acne.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/dctlift.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/gender.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/logexp.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/mel.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/mtx.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/mtxopt.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/smoother.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/spline.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/specsub.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/vad.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/vq1500.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flblocks/window.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/combiner.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/dist16.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/genfilt.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/lkahead.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/median.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/pitchco.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/shs_vuv.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/slidhist.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/statio.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/subsamp.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/trigglr.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/blocks/flfxblks/voicing.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/ctxdata/ctxdata.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/ctxdata/langdata.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/tos/mqueue.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/tos/tinyos.c"),
            Object(NonMatching, "gssdk_lib/asrpho/common/fastallo/fastallo.c"),
            Object(NonMatching, "gssdk_lib/common/csspi/csspi.c"),
            Object(NonMatching, "gssdk_lib/common/safeh/safeh.c"),
            Object(NonMatching, "gssdk_lib/common/osspi/osspi.c"),
            Object(NonMatching, "gssdk_lib/common/rsrc/rsrc.c"),
        ],
    },
    {
        "lib": "libhu",
        "mw_version": config.linker_version,
        "cflags": cflags_libhu,
        "host": False,
        "objects": [
            Object(Matching, "libhu/setvf.c"),
            Object(Matching, "libhu/subvf.c"),
        ],
    },
    {
        "lib": "msm",
        "mw_version": "GC/1.2.5",
        "cflags": cflags_msm,
        "host": False,
        "objects": [
            Object(Matching, "msm/msmsys.c"),
            Object(Matching, "msm/msmmem.c"),
            Object(Matching, "msm/msmfio.c"),
            Object(Matching, "msm/msmmus.c"),
            Object(Matching, "msm/msmse.c"),
            Object(NonMatching, "msm/msmstream.c"),
        ],
    },
    {
        "lib": "zlib",
        "mw_version": config.linker_version,
        "cflags": cflags_zlib,
        "host": False,
        "objects": [
            Object(Matching, "zlib/adler32.c"),
            Object(Matching, "zlib/inflate.c"),
            Object(Matching, "zlib/infblock.c"),
            Object(Matching, "zlib/infcodes.c"),
            Object(Matching, "zlib/infutil.c"),
            Object(Matching, "zlib/inftrees.c"),
            Object(Matching, "zlib/inffast.c"),
            Object(Matching, "zlib/zutil.c"),
        ],
    },
    {
        "lib": "board",
        "mw_version": config.linker_version,
        "cflags": cflags_game,
        "host": False,
        "objects": [
            Object(Matching, "board/exit.c"),
            Object(Matching, "board/board.c"),
            Object(NonMatching, "board/math.c", extra_cflags=["-O3,p", "-char signed", "-opt nopeephole"]),
            Object(Matching, "board/camera.c"),
            Object(NonMatching, "board/player.c"),
            Object(NonMatching, "board/snpc.c"),
            Object(Matching, "board/object.c"),
            Object(Matching, "board/window.c"),
            Object(NonMatching, "board/audio.c"),
            Object(Matching, "board/comchoice.c"),
            Object(Matching, "board/scroll.c"),
            Object(NonMatching, "board/masu.c"),
            Object(Matching, "board/coin.c"),
            Object(Matching, "board/star.c"),
            Object(Matching, "board/padall.c"),
            Object(NonMatching, "board/dice.c", extra_cflags=["-O3,p", "-opt nopeephole"]),
            Object(Matching, "board/status.c"),
            Object(NonMatching, "board/opening.c"),
            Object(Matching, "board/pause.c"),
            Object(Matching, "board/tutorial.c"),
            Object(Matching, "board/roulette.c"),
            Object(NonMatching, "board/capselect.c"),
            Object(NonMatching, "board/capmove.c"),
            Object(Matching, "board/capthrow.c"),
            Object(Matching, "board/captrap.c"),
            Object(NonMatching, "board/capspecial.c"),
            Object(NonMatching, "board/capsule.c"),
            Object(NonMatching, "board/capevent.c"),
            Object(NonMatching, "board/shopevent.c"),
            Object(Matching, "board/guide.c"),
            Object(NonMatching, "board/branch.c"),
            Object(NonMatching, "board/mgcall.c"),
            Object(NonMatching, "board/effect.c", extra_cflags=["-O3,p", "-opt nopeephole"]),
            Object(NonMatching, "board/config.c"),
            Object(Matching, "board/gate.c"),
            Object(NonMatching, "board/last5.c"),
            Object(Matching, "board/telop.c"),
            Object(NonMatching, "board/wipe.c"),
            Object(NonMatching, "board/single.c"),
            Object(Matching, "board/malloc.c"),
        ],
    },
    {
        "lib": "REL",
        "mw_version": config.linker_version,
        "cflags": cflags_rel,
        "host": False,
        "objects": [
            Object(Matching, "REL/empty.c"),  # Must be marked as matching
            Object(
                NonMatching,
                "REL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
            ),
        ],
    },
    Rel(
        "bootDll",
        objects={
            Object(Matching, "REL/bootDll/boot.c"),
            Object(Matching, "REL/bootDll/data.c"),
            Object(Matching, "REL/bootDll/opening.c"),
        },
    ),
    Rel(
        "instDll",
        objects={
            Object(NonMatching, "REL/instDll/inst.c"),
        },
    ),
    Rel(
        "m616dll",
        objects={
            Object(Matching, "REL/m616dll/m616.c"),
            Object(Matching, "REL/m616dll/setup.c"),
            Object(Matching, "REL/m616dll/motion.c"),
            Object(Matching, "REL/m616dll/com.c"),
        },
    ),
    Rel(
        "m621dll",
        objects={
            Object(NonMatching, "REL/m621dll/m621.c"),
        },
    ),
    Rel(
        "m612dll",
        objects={
            Object(Matching, "REL/m612dll/m612.c"),
        },
    ),
    Rel(
        "resultDll",
        objects={
            Object(NonMatching, "REL/resultDll/result.c"),
            Object(NonMatching, "REL/resultDll/team.c"),
            Object(Matching, "REL/resultDll/battle.c"),
            Object(NonMatching, "REL/resultDll/effect.c"),
        },
    ),
    Rel(
        "m608dll",
        objects={
            Object(Matching, "REL/m608dll/m608.c"),
            Object(Matching, "REL/m608dll/setup.c"),
            Object(Matching, "REL/m608dll/sub.c"),
        },
    ),
    Rel(
        "m650dll",
        objects={
            Object(Matching, "REL/m650dll/m650.c"),
            Object(NonMatching, "REL/m650dll/player.c"),
            Object(Matching, "REL/m650dll/obst.c"),
        },
    ),
    Rel(
        "m670dll",
        objects={
            Object(Matching, "REL/m670dll/m670.c"),
            Object(Matching, "REL/m670dll/setup.c"),
            Object(Matching, "REL/m670dll/player.c"),
            Object(Matching, "REL/m670dll/stage.c"),
            Object(Matching, "REL/m670dll/com.c"),
        },
    ),
    Rel(
        "m635dll",
        objects={
            Object(Matching, "REL/m635dll/m635.c"),
            Object(Matching, "REL/m635dll/object.c"),
        },
    ),
    Rel(
        "w01Dll",
        objects={
            Object(NonMatching, "REL/w01Dll/w01.c"),
        },
    ),
    Rel(
        "w02Dll",
        objects={
            Object(NonMatching, "REL/w02Dll/w02.c"),
        },
    ),
    Rel(
        "w03Dll",
        objects={
            Object(NonMatching, "REL/w03Dll/w03.c"),
        },
    ),
    Rel(
        "w04Dll",
        objects={
            Object(NonMatching, "REL/w04Dll/w04.c"),
        },
    ),
    Rel(
        "w05Dll",
        objects={
            Object(NonMatching, "REL/w05Dll/w05.c"),
        },
    ),
    Rel(
        "w06Dll",
        objects={
            Object(NonMatching, "REL/w06Dll/w06.c"),
        },
    ),
    Rel(
        "mdminidll",
        objects={
            Object(NonMatching, "REL/mdminidll/mdmini.c"),
            Object(Matching, "REL/mdminidll/effect.c"),
        },
    ),
    Rel(
        "mgmfreedll",
        objects={
            Object(NonMatching, "REL/mgmfreedll/mgmfree.c"),
            Object(Matching, "REL/mgmfreedll/util.c"),
        },
    ),
    Rel(
        "m651dll",
        objects={
            Object(Matching, "REL/m651dll/m651.c"),
            Object(Matching, "REL/m651dll/game.c"),
        },
    ),
    Rel(
        "m657Dll",
        objects={
            Object(Matching, "REL/m657Dll/m657.c"),
            Object(Matching, "REL/m657Dll/stage.c"),
            Object(Matching, "REL/m657Dll/player.c"),
            Object(Matching, "REL/m657Dll/score.c"),
            Object(Matching, "REL/m657Dll/com.c"),
            Object(Matching, "REL/m657Dll/esp.c"),
        },
    ),
    Rel(
        "m629Dll",
        objects={
            Object(NonMatching, "REL/m629Dll/m629.c"),
        },
    ),
    Rel(
        "m640dll",
        objects={
            Object(Matching, "REL/m640dll/m640.c"),
            Object(NonMatching, "REL/m640dll/object.c"),
        },
    ),
    Rel(
        "m659Dll",
        objects={
            Object(Matching, "REL/m659Dll/m659.c"),
            Object(Matching, "REL/m659Dll/player.c"),
            Object(Matching, "REL/m659Dll/stage.c"),
            Object(Matching, "REL/m659Dll/coll.c"),
            Object(Matching, "REL/m659Dll/ship.c"),
            Object(Matching, "REL/m659Dll/com.c"),
        },
    ),
    Rel(
        "m636dll",
        objects={
            Object(NonMatching, "REL/m636dll/m636.c"),
        },
    ),
    Rel(
        "m658dll",
        objects={
            Object(NonMatching, "REL/m658dll/m658.c"),
        },
    ),
    Rel(
        "m632dll",
        objects={
            Object(NonMatching, "REL/m632dll/m632.c"),
        },
    ),
    Rel(
        "m633dll",
        objects={
            Object(Matching, "REL/m633dll/m633.c"),
            Object(Matching, "REL/m633dll/setup.c"),
            Object(Matching, "REL/m633dll/cannon.c"),
            Object(Matching, "REL/m633dll/com.c"),
            Object(Matching, "REL/m633dll/shot.c"),
            Object(Matching, "REL/m633dll/camera.c"),
        },
    ),
    Rel(
        "m667dll",
        objects={
            Object(NonMatching, "REL/m667dll/m667.c"),
            Object(NonMatching, "REL/m667dll/util.c"),
            Object(Matching, "REL/m667dll/model.c"),
        },
    ),
    Rel(
        "m638Dll",
        objects={
            Object(Matching, "REL/m638Dll/m638.c"),
            Object(Matching, "REL/m638Dll/player.c"),
        },
    ),
    Rel(
        "m637dll",
        objects={
            Object(Matching, "REL/m637dll/m637.c"),
            Object(Matching, "REL/m637dll/game.c"),
        },
    ),
    Rel(
        "m630dll",
        objects={
            Object(Matching, "REL/m630dll/m630.c"),
            Object(Matching, "REL/m630dll/game.c"),
            Object(Matching, "REL/m630dll/util.c"),
        },
    ),
    Rel(
        "m642dll",
        objects={
            Object(Matching, "REL/m642dll/m642.c"),
            Object(Matching, "REL/m642dll/seesaw.c"),
            Object(Matching, "REL/m642dll/util.c"),
            Object(Matching, "REL/m642dll/model.c"),
        },
    ),
    Rel(
        "m668DLL",
        objects={
            Object(Matching, "REL/m668DLL/setup.c"),
            Object(Matching, "REL/m668DLL/vecmath.c"),
            Object(Matching, "REL/m668DLL/hit.c"),
            Object(Matching, "REL/m668DLL/m668.c"),
        },
    ),
    Rel(
        "m644dll",
        objects={
            Object(Matching, "REL/m644dll/m644.c"),
            Object(Matching, "REL/m644dll/camera.c"),
            Object(Matching, "REL/m644dll/stage.c"),
            Object(NonMatching, "REL/m644dll/player.c"),
            Object(Matching, "REL/m644dll/rock.c"),
            Object(Matching, "REL/m644dll/cart.c"),
            Object(Matching, "REL/m644dll/gauge.c"),
        },
    ),
    Rel(
        "openingDll",
        objects={
            Object(NonMatching, "REL/openingDll/opening.c"),
        },
    ),
    Rel(
        "meschkdll",
        objects={
            Object(Matching, "REL/meschkdll/meschk.c"),
        },
    ),
    Rel(
        "selmenuDll",
        objects={
            Object(NonMatching, "REL/selmenuDll/selmenu.c"),
        },
    ),
    Rel(
        "s01Dll",
        objects={
            Object(NonMatching, "REL/s01Dll/s01.c"),
        },
    ),
    Rel(
        "s02Dll",
        objects={
            Object(Matching, "REL/s02Dll/s02.c"),
        },
    ),
    Rel(
        "s03Dll",
        objects={
            Object(Matching, "REL/s03Dll/s03.c"),
        },
    ),
    Rel(
        "w10Dll",
        objects={
            Object(Matching, "REL/w10Dll/w10.c"),
        },
    ),
    Rel(
        "w11Dll",
        objects={
            Object(Matching, "REL/w11Dll/w11.c"),
        },
    ),
    Rel(
        "safdll",
        objects={
            Object(Matching, "REL/safdll/saf.c"),
        },
    ),
    Rel(
        "ttwarsdll",
        objects={
            Object(Matching, "REL/ttwarsdll/ttwars.c"),
        },
    ),
    Rel(
        "m601Dll",
        objects={
            Object(NonMatching, "REL/m601Dll/m601.c"),
        },
    ),
    Rel(
        "m646Dll",
        objects={
            Object(Matching, "REL/m646Dll/m646.c"),
            Object(Matching, "REL/m646Dll/ball.c"),
            Object(NonMatching, "REL/m646Dll/coll.c"),
            Object(Matching, "REL/m646Dll/stage.c"),
            Object(Matching, "REL/m646Dll/player.c"),
            Object(Matching, "REL/m646Dll/target.c"),
            Object(Matching, "REL/m646Dll/score.c"),
            Object(Matching, "REL/m646Dll/com.c"),
            Object(Matching, "REL/m646Dll/sound.c"),
        },
    ),
    Rel(
        "m649Dll",
        objects={
            Object(Matching, "REL/m649Dll/m649.c"),
            Object(Matching, "REL/m649Dll/lib.c"),
            Object(NonMatching, "REL/m649Dll/player.c"),
            Object(NonMatching, "REL/m649Dll/object.c"),
            Object(Matching, "REL/m649Dll/draw.c"),
            Object(Matching, "REL/m649Dll/score.c"),
        },
    ),
    Rel(
        "m656DLL",
        objects={
            Object(Matching, "REL/m656DLL/setup.c"),
            Object(Matching, "REL/m656DLL/vecmath.c"),
            Object(Matching, "REL/m656DLL/col.c"),
            Object(Matching, "REL/m656DLL/m656.c"),
        },
    ),
    Rel(
        "sequencedll",
        objects={
            Object(Matching, "REL/sequencedll/sequence.c"),
        },
    ),
    Rel(
        "actmanDLL",
        objects={
            Object(Matching, "REL/actmanDLL/actman.c"),
        },
    ),
    Rel(
        "miraclebookdll",
        objects={
            Object(NonMatching, "REL/miraclebookdll/miraclebook.c"),
        },
    ),
    Rel(
        "staffdll",
        objects={
            Object(Matching, "REL/staffdll/staff.c"),
        },
    ),
    Rel(
        "m627dll",
        objects={
            Object(Matching, "REL/m627dll/m627.c"),
            Object(Matching, "REL/m627dll/game.c"),
        },
    ),
    Rel(
        "m602Dll",
        objects={
            Object(Matching, "REL/m602Dll/m602.c"),
            Object(Matching, "REL/m602Dll/camera.c"),
            Object(Matching, "REL/m602Dll/card.c"),
            Object(Matching, "REL/m602Dll/stage.c"),
            Object(NonMatching, "REL/m602Dll/player.c"),
            Object(Matching, "REL/m602Dll/timer.c"),
            Object(NonMatching, "REL/m602Dll/score.c"),
        },
    ),
    Rel(
        "m662dll",
        objects={
            Object(Matching, "REL/m662dll/m662.c"),
            Object(NonMatching, "REL/m662dll/game.c"),
            Object(Matching, "REL/m662dll/stage.c"),
            Object(Matching, "REL/m662dll/end.c"),
        },
    ),
    Rel(
        "m631Dll",
        objects={
            Object(Matching, "REL/m631Dll/m631.c"),
            Object(NonMatching, "REL/m631Dll/player.c"),
            Object(Matching, "REL/m631Dll/coll.c"),
        },
    ),
    Rel(
        "m614Dll",
        objects={
            Object(NonMatching, "REL/m614Dll/m614.c"),
        },
    ),
    Rel(
        "m647dll",
        objects={
            Object(Matching, "REL/m647dll/m647.c"),
            Object(NonMatching, "REL/m647dll/game.c"),
            Object(NonMatching, "REL/m647dll/stage.c"),
            Object(Matching, "REL/m647dll/confetti.c"),
        },
    ),
    Rel(
        "m680Dll",
        objects={
            Object(NonMatching, "REL/m680Dll/m680.c"),
            Object(Matching, "REL/m680Dll/player.c"),
        },
    ),
    Rel(
        "m664dll",
        objects={
            Object(Matching, "REL/m664dll/m664.c"),
            Object(Matching, "REL/m664dll/game.c"),
        },
    ),
    Rel(
        "m643DLL",
        objects={
            Object(Matching, "REL/m643DLL/setup.c"),
            Object(Matching, "REL/m643DLL/vecmath.c"),
            Object(Matching, "REL/m643DLL/m643.c"),
        },
    ),
    Rel(
        "m620Dll",
        objects={
            Object(Matching, "REL/m620Dll/m620.c"),
            Object(Matching, "REL/m620Dll/lib.c"),
            Object(Matching, "REL/m620Dll/player.c"),
            Object(Matching, "REL/m620Dll/object.c"),
            Object(Matching, "REL/m620Dll/effect.c"),
            Object(Matching, "REL/m620Dll/score.c"),
            Object(Matching, "REL/m620Dll/hit.c"),
        },
    ),
    Rel(
        "m675Dll",
        objects={
            Object(Matching, "REL/m675Dll/m675.c"),
            Object(Matching, "REL/m675Dll/lib.c"),
            Object(Matching, "REL/m675Dll/player.c"),
            Object(Matching, "REL/m675Dll/object.c"),
            Object(Matching, "REL/m675Dll/draw.c"),
            Object(Matching, "REL/m675Dll/score.c"),
            Object(Matching, "REL/m675Dll/hit.c"),
        },
    ),
    Rel(
        "m674Dll",
        objects={
            Object(Matching, "REL/m674Dll/m674.c"),
            Object(Matching, "REL/m674Dll/lib.c"),
            Object(Matching, "REL/m674Dll/player.c"),
            Object(Matching, "REL/m674Dll/object.c"),
            Object(Matching, "REL/m674Dll/draw.c"),
            Object(Matching, "REL/m674Dll/score.c"),
            Object(Matching, "REL/m674Dll/coll.c"),
        },
    ),
    Rel(
        "m676Dll",
        objects={
            Object(Matching, "REL/m676Dll/m676.c"),
            Object(Matching, "REL/m676Dll/lib.c"),
            Object(Matching, "REL/m676Dll/player.c"),
            Object(Matching, "REL/m676Dll/object.c"),
            Object(Matching, "REL/m676Dll/draw.c"),
            Object(Matching, "REL/m676Dll/score.c"),
            Object(Matching, "REL/m676Dll/hit.c"),
        },
    ),
    Rel(
        "m626Dll",
        objects={
            Object(Matching, "REL/m626Dll/m626.c"),
            Object(Matching, "REL/m626Dll/lib.c"),
            Object(Matching, "REL/m626Dll/player.c"),
            Object(Matching, "REL/m626Dll/object.c"),
            Object(Matching, "REL/m626Dll/draw.c"),
            Object(Matching, "REL/m626Dll/hit.c"),
        },
    ),
    Rel(
        "m663dll",
        objects={
            Object(Matching, "REL/m663dll/m663.c"),
            Object(Matching, "REL/m663dll/game.c"),
            Object(Matching, "REL/m663dll/stage.c"),
            Object(Matching, "REL/m663dll/end.c"),
            Object(Matching, "REL/m663dll/com.c"),
            Object(Matching, "REL/m663dll/score.c"),
        },
    ),
    Rel(
        "m622DLL",
        objects={
            Object(Matching, "REL/m622DLL/gamemaster.cpp"),
            Object(Matching, "REL/m622DLL/belt.cpp"),
            Object(Matching, "REL/m622DLL/objectsetup.cpp"),
            Object(Matching, "REL/m622DLL/camera_obj.cpp"),
            Object(Matching, "REL/m622DLL/effect.cpp"),
            Object(Matching, "REL/m622DLL/stage.cpp"),
            Object(Matching, "REL/m622DLL/player.cpp"),
            Object(Matching, "REL/m622DLL/score.cpp"),
            Object(Matching, "REL/m622DLL/water.cpp"),
            Object(Matching, "REL/m622DLL/sound3d.cpp"),
            Object(Matching, "REL/m622DLL/heap.cpp"),
            Object(Matching, "REL/m622DLL/new.cpp"),
            Object(Matching, "REL/m622DLL/camera.cpp"),
            Object(Matching, "REL/m622DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m622DLL/debug.cpp"),
            Object(Matching, "REL/m622DLL/divide.cpp"),
            Object(Matching, "REL/m622DLL/free.cpp"),
            Object(Matching, "REL/m622DLL/linknode.cpp"),
            Object(Matching, "REL/m622DLL/gameobject.cpp"),
            Object(Matching, "REL/m622DLL/minigame_core.cpp"),
            Object(Matching, "REL/m622DLL/model.cpp"),
            Object(Matching, "REL/m622DLL/mt19937.cpp"),
            Object(Matching, "REL/m622DLL/random.cpp"),
            Object(Matching, "REL/m622DLL/startup.cpp"),
            Object(Matching, "REL/m622DLL/subthread.cpp"),
            Object(Matching, "REL/m622DLL/thread.cpp"),
            Object(Matching, "REL/m622DLL/timer.cpp"),
        },
    ),
    Rel(
        "m618dll",
        objects={
            Object(Matching, "REL/m618dll/m618.c"),
            Object(Matching, "REL/m618dll/game.c"),
        },
    ),
    Rel(
        "m679dll",
        objects={
            Object(Matching, "REL/m679dll/m679.c"),
            Object(Matching, "REL/m679dll/maze.c"),
        },
    ),
    Rel(
        "m619Dll",
        objects={
            Object(Matching, "REL/m619Dll/m619.c"),
            Object(Matching, "REL/m619Dll/player.c"),
            Object(Matching, "REL/m619Dll/effect.c"),
            Object(Matching, "REL/m619Dll/coll.c"),
        },
    ),
    Rel(
        "m666dll",
        objects={
            Object(Matching, "REL/m666dll/m666.c"),
            Object(Matching, "REL/m666dll/game.c"),
        },
    ),
    Rel(
        "m645DLL",
        objects={
            Object(Matching, "REL/m645DLL/setup.c"),
            Object(Matching, "REL/m645DLL/vecmath.c"),
            Object(Matching, "REL/m645DLL/col.c"),
            Object(Matching, "REL/m645DLL/m645.c", extra_cflags=["-char signed"]),
        },
    ),
    Rel(
        "m615DLL",
        objects={
            Object(Matching, "REL/m615DLL/setup.c"),
            Object(Matching, "REL/m615DLL/vecmath.c"),
            Object(Matching, "REL/m615DLL/col.c"),
            Object(Matching, "REL/m615DLL/hit.c"),
            Object(Matching, "REL/m615DLL/m615.c"),
        },
    ),
    Rel(
        "mgmtournamentdll",
        objects={
            Object(Matching, "REL/mgmtournamentdll/movie.c"),
            Object(Matching, "REL/mgmtournamentdll/camera.c"),
            Object(Matching, "REL/mgmtournamentdll/window.c"),
            Object(Matching, "REL/mgmtournamentdll/stage.c"),
            Object(Matching, "REL/mgmtournamentdll/host.c"),
            Object(Matching, "REL/mgmtournamentdll/player.c"),
            Object(Matching, "REL/mgmtournamentdll/main.c"),
            Object(Matching, "REL/mgmtournamentdll/util.c"),
        },
    ),
    Rel(
        "mgmrenshodll",
        objects={
            Object(Matching, "REL/mgmrenshodll/movie.c"),
            Object(Matching, "REL/mgmrenshodll/camera.c"),
            Object(Matching, "REL/mgmrenshodll/window.c"),
            Object(Matching, "REL/mgmrenshodll/stage.c"),
            Object(Matching, "REL/mgmrenshodll/guide.c"),
            Object(Matching, "REL/mgmrenshodll/player.c"),
            Object(Matching, "REL/mgmrenshodll/main.c"),
        },
    ),
    Rel(
        "m607DLL",
        objects={
            Object(Matching, "REL/m607DLL/setup.c"),
            Object(Matching, "REL/m607DLL/m607.c"),
        },
    ),
    Rel(
        "m669DLL",
        objects={
            Object(Matching, "REL/m669DLL/setup.c"),
            Object(Matching, "REL/m669DLL/vecmath.c"),
            Object(Matching, "REL/m669DLL/col.c"),
            Object(Matching, "REL/m669DLL/m669.c"),
        },
    ),
    Rel(
        "m606Dll",
        objects={
            Object(NonMatching, "REL/m606Dll/m606.c"),
        },
    ),
    Rel(
        "mgmdecathlondll",
        objects={
            Object(Matching, "REL/mgmdecathlondll/camera.c"),
            Object(Matching, "REL/mgmdecathlondll/window.c"),
            Object(Matching, "REL/mgmdecathlondll/stage.c"),
            Object(Matching, "REL/mgmdecathlondll/guide.c"),
            Object(Matching, "REL/mgmdecathlondll/player.c"),
            Object(Matching, "REL/mgmdecathlondll/score.c"),
            Object(Matching, "REL/mgmdecathlondll/main.c"),
        },
    ),
    Rel(
        "optionDll",
        objects={
            Object(Matching, "REL/optionDll/option.c"),
            Object(Matching, "REL/optionDll/record.c"),
            Object(Matching, "REL/optionDll/sound.c"),
            Object(Matching, "REL/optionDll/mic.c"),
            Object(Matching, "REL/optionDll/model.c"),
        },
    ),
    Rel(
        "endingdll",
        objects={
            Object(NonMatching, "REL/endingdll/ending.c"),
            Object(Matching, "REL/endingdll/effect.c"),
        },
    ),
    Rel(
        "mgmbingodll",
        objects={
            Object(Matching, "REL/mgmbingodll/movie.c"),
            Object(Matching, "REL/mgmbingodll/camera.c"),
            Object(Matching, "REL/mgmbingodll/window.c"),
            Object(NonMatching, "REL/mgmbingodll/card.c"),
            Object(Matching, "REL/mgmbingodll/player.c"),
            Object(Matching, "REL/mgmbingodll/guide.c"),
            Object(Matching, "REL/mgmbingodll/main.c"),
            Object(Matching, "REL/mgmbingodll/util.c"),
        },
    ),
    Rel(
        "m604DLL",
        objects={
            Object(Matching, "REL/m604DLL/intro.cpp"),
            Object(Matching, "REL/m604DLL/input.cpp"),
            Object(Matching, "REL/m604DLL/confetti.cpp"),
            Object(Matching, "REL/m604DLL/effring.cpp"),
            Object(Matching, "REL/m604DLL/gamemaster.cpp"),
            Object(Matching, "REL/m604DLL/objectsetup.cpp"),
            Object(Matching, "REL/m604DLL/camera_obj.cpp"),
            Object(Matching, "REL/m604DLL/stage.cpp"),
            Object(Matching, "REL/m604DLL/misc.cpp"),
            Object(Matching, "REL/m604DLL/patapata.cpp"),
            Object(Matching, "REL/m604DLL/player.cpp"),
            Object(Matching, "REL/m604DLL/score.cpp"),
            Object(Matching, "REL/m604DLL/splash.cpp"),
            Object(Matching, "REL/m604DLL/audio.cpp"),
            Object(Matching, "REL/m604DLL/effect.cpp"),
            Object(Matching, "REL/m604DLL/heap.cpp"),
            Object(Matching, "REL/m604DLL/new.cpp"),
            Object(Matching, "REL/m604DLL/camera.cpp"),
            Object(Matching, "REL/m604DLL/divide.cpp"),
            Object(Matching, "REL/m604DLL/free.cpp"),
            Object(Matching, "REL/m604DLL/linknode.cpp"),
            Object(Matching, "REL/m604DLL/gameobject.cpp"),
            Object(Matching, "REL/m604DLL/minigame_core.cpp"),
            Object(Matching, "REL/m604DLL/model.cpp"),
            Object(Matching, "REL/m604DLL/mt19937.cpp"),
            Object(Matching, "REL/m604DLL/random.cpp"),
            Object(Matching, "REL/m604DLL/startup.cpp"),
            Object(Matching, "REL/m604DLL/subthread.cpp"),
            Object(Matching, "REL/m604DLL/thread.cpp"),
            Object(Matching, "REL/m604DLL/timer.cpp"),
        },
    ),
    Rel(
        "m648DLL",
        objects={
            Object(Matching, "REL/m648DLL/target.cpp"),
            Object(Matching, "REL/m648DLL/butterfly.cpp"),
            Object(Matching, "REL/m648DLL/angle.cpp"),
            Object(Matching, "REL/m648DLL/gamemaster.cpp"),
            Object(NonMatching, "REL/m648DLL/button.cpp"),
            Object(Matching, "REL/m648DLL/kuribo.cpp"),
            Object(Matching, "REL/m648DLL/objectsetup.cpp"),
            Object(Matching, "REL/m648DLL/camera_obj.cpp"),
            Object(Matching, "REL/m648DLL/effect.cpp"),
            Object(Matching, "REL/m648DLL/stage.cpp"),
            Object(Matching, "REL/m648DLL/player.cpp"),
            Object(Matching, "REL/m648DLL/score.cpp"),
            Object(Matching, "REL/m648DLL/sound3d.cpp"),
            Object(Matching, "REL/m648DLL/heap.cpp"),
            Object(Matching, "REL/m648DLL/heapsize.cpp"),
            Object(Matching, "REL/m648DLL/new.cpp"),
            Object(Matching, "REL/m648DLL/camera.cpp"),
            Object(Matching, "REL/m648DLL/camera_ut0.cpp"),
            Object(Matching, "REL/m648DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m648DLL/ctrl_point.cpp"),
            Object(Matching, "REL/m648DLL/debug.cpp"),
            Object(NonMatching, "REL/m648DLL/event.cpp"),
            Object(Matching, "REL/m648DLL/game_object.cpp"),
            Object(NonMatching, "REL/m648DLL/game_object_man.cpp"),
            Object(Matching, "REL/m648DLL/divide.cpp"),
            Object(Matching, "REL/m648DLL/free.cpp"),
            Object(Matching, "REL/m648DLL/linknode.cpp"),
            Object(Matching, "REL/m648DLL/gameobject.cpp"),
            Object(Matching, "REL/m648DLL/minigame_core.cpp"),
            Object(Matching, "REL/m648DLL/model.cpp"),
            Object(Matching, "REL/m648DLL/mt19937.cpp"),
            Object(Matching, "REL/m648DLL/random.cpp"),
            Object(Matching, "REL/m648DLL/scene_shadow.cpp"),
            Object(Matching, "REL/m648DLL/startup.cpp"),
            Object(Matching, "REL/m648DLL/subthread.cpp"),
            Object(Matching, "REL/m648DLL/thread.cpp"),
            Object(Matching, "REL/m648DLL/timer.cpp"),
        },
    ),
    Rel(
        "m624DLL",
        objects={
            Object(Matching, "REL/m624DLL/attacker.cpp"),
            Object(Matching, "REL/m624DLL/input.cpp"),
            Object(NonMatching, "REL/m624DLL/obstacle.cpp"),
            Object(Matching, "REL/m624DLL/gamemaster.cpp"),
            Object(Matching, "REL/m624DLL/objectsetup.cpp"),
            Object(Matching, "REL/m624DLL/camera_obj.cpp"),
            Object(Matching, "REL/m624DLL/man_map.cpp"),
            Object(Matching, "REL/m624DLL/man_object.cpp"),
            Object(Matching, "REL/m624DLL/player.cpp"),
            Object(Matching, "REL/m624DLL/player_runner.cpp"),
            Object(Matching, "REL/m624DLL/player_table_1vs1.cpp"),
            Object(Matching, "REL/m624DLL/sound3d.cpp"),
            Object(Matching, "REL/m624DLL/heap.cpp"),
            Object(Matching, "REL/m624DLL/new.cpp"),
            Object(Matching, "REL/m624DLL/com_pad.cpp"),
            Object(Matching, "REL/m624DLL/camera.cpp"),
            Object(Matching, "REL/m624DLL/camera_ut0.cpp"),
            Object(Matching, "REL/m624DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m624DLL/ctrl_point.cpp"),
            Object(Matching, "REL/m624DLL/debug.cpp"),
            Object(NonMatching, "REL/m624DLL/event.cpp"),
            Object(Matching, "REL/m624DLL/game_object.cpp"),
            Object(NonMatching, "REL/m624DLL/game_object_man.cpp"),
            Object(Matching, "REL/m624DLL/handle.cpp"),
            Object(Matching, "REL/m624DLL/divide.cpp"),
            Object(Matching, "REL/m624DLL/free.cpp"),
            Object(Matching, "REL/m624DLL/linknode.cpp"),
            Object(Matching, "REL/m624DLL/gameobject.cpp"),
            Object(Matching, "REL/m624DLL/minigame_core.cpp"),
            Object(Matching, "REL/m624DLL/model.cpp"),
            Object(Matching, "REL/m624DLL/mt19937.cpp"),
            Object(Matching, "REL/m624DLL/random.cpp"),
            Object(Matching, "REL/m624DLL/scene_shadow.cpp"),
            Object(Matching, "REL/m624DLL/startup.cpp"),
            Object(Matching, "REL/m624DLL/subthread.cpp"),
            Object(Matching, "REL/m624DLL/thread.cpp"),
            Object(Matching, "REL/m624DLL/timer.cpp"),
        },
    ),
    Rel(
        "m652DLL",
        objects={
            Object(Matching, "REL/m652DLL/com.cpp"),
            Object(Matching, "REL/m652DLL/gamemaster.cpp"),
            Object(Matching, "REL/m652DLL/carrier.cpp"),
            Object(Matching, "REL/m652DLL/objectsetup.cpp"),
            Object(Matching, "REL/m652DLL/camera_obj.cpp"),
            Object(Matching, "REL/m652DLL/man_map.cpp"),
            Object(Matching, "REL/m652DLL/player.cpp"),
            Object(Matching, "REL/m652DLL/player_table_1vs1.cpp"),
            Object(Matching, "REL/m652DLL/sound3d.cpp"),
            Object(Matching, "REL/m652DLL/heap.cpp"),
            Object(Matching, "REL/m652DLL/new.cpp"),
            Object(Matching, "REL/m652DLL/com_pad.cpp"),
            Object(Matching, "REL/m652DLL/camera.cpp"),
            Object(Matching, "REL/m652DLL/camera_ut0.cpp"),
            Object(Matching, "REL/m652DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m652DLL/ctrl_point.cpp"),
            Object(Matching, "REL/m652DLL/chara_motion.cpp"),
            Object(Matching, "REL/m652DLL/debug.cpp"),
            Object(NonMatching, "REL/m652DLL/event.cpp"),
            Object(Matching, "REL/m652DLL/game_object.cpp"),
            Object(NonMatching, "REL/m652DLL/game_object_man.cpp"),
            Object(Matching, "REL/m652DLL/divide.cpp"),
            Object(Matching, "REL/m652DLL/free.cpp"),
            Object(Matching, "REL/m652DLL/linknode.cpp"),
            Object(Matching, "REL/m652DLL/gameobject.cpp"),
            Object(Matching, "REL/m652DLL/minigame_core.cpp"),
            Object(Matching, "REL/m652DLL/model.cpp"),
            Object(Matching, "REL/m652DLL/mt19937.cpp"),
            Object(Matching, "REL/m652DLL/p_info.cpp"),
            Object(Matching, "REL/m652DLL/random.cpp"),
            Object(Matching, "REL/m652DLL/scene_shadow.cpp"),
            Object(Matching, "REL/m652DLL/startup.cpp"),
            Object(Matching, "REL/m652DLL/subthread.cpp"),
            Object(Matching, "REL/m652DLL/thread.cpp"),
            Object(Matching, "REL/m652DLL/timer.cpp"),
        },
    ),
    Rel(
        "m654DLL",
        objects={
            Object(Matching, "REL/m654DLL/input.cpp"),
            Object(Matching, "REL/m654DLL/gamemaster.cpp"),
            Object(Matching, "REL/m654DLL/objectsetup.cpp"),
            Object(Matching, "REL/m654DLL/camera_obj.cpp"),
            Object(Matching, "REL/m654DLL/man_map.cpp"),
            Object(Matching, "REL/m654DLL/player.cpp"),
            Object(Matching, "REL/m654DLL/score.cpp"),
            Object(Matching, "REL/m654DLL/icon.cpp"),
            Object(Matching, "REL/m654DLL/switch_panel.cpp"),
            Object(Matching, "REL/m654DLL/player_table_1vs1.cpp"),
            Object(Matching, "REL/m654DLL/sound3d.cpp"),
            Object(Matching, "REL/m654DLL/heap.cpp"),
            Object(Matching, "REL/m654DLL/new.cpp"),
            Object(Matching, "REL/m654DLL/com_pad.cpp"),
            Object(Matching, "REL/m654DLL/camera.cpp"),
            Object(Matching, "REL/m654DLL/camera_ut0.cpp"),
            Object(Matching, "REL/m654DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m654DLL/ctrl_point.cpp"),
            Object(Matching, "REL/m654DLL/chara_motion.cpp"),
            Object(Matching, "REL/m654DLL/debug.cpp"),
            Object(NonMatching, "REL/m654DLL/event.cpp"),
            Object(Matching, "REL/m654DLL/game_object.cpp"),
            Object(NonMatching, "REL/m654DLL/game_object_man.cpp"),
            Object(Matching, "REL/m654DLL/divide.cpp"),
            Object(Matching, "REL/m654DLL/free.cpp"),
            Object(Matching, "REL/m654DLL/linknode.cpp"),
            Object(Matching, "REL/m654DLL/gameobject.cpp"),
            Object(Matching, "REL/m654DLL/minigame_core.cpp"),
            Object(Matching, "REL/m654DLL/model.cpp"),
            Object(Matching, "REL/m654DLL/mt19937.cpp"),
            Object(Matching, "REL/m654DLL/p_info.cpp"),
            Object(Matching, "REL/m654DLL/random.cpp"),
            Object(Matching, "REL/m654DLL/scene_shadow.cpp"),
            Object(Matching, "REL/m654DLL/startup.cpp"),
            Object(Matching, "REL/m654DLL/subthread.cpp"),
            Object(Matching, "REL/m654DLL/thread.cpp"),
            Object(Matching, "REL/m654DLL/timer.cpp"),
        },
    ),
    Rel(
        "m681DLL",
        objects={
            Object(Matching, "REL/m681DLL/hole.cpp"),
            Object(Matching, "REL/m681DLL/world.cpp"),
            Object(Matching, "REL/m681DLL/gamemaster.cpp"),
            Object(Matching, "REL/m681DLL/referee.cpp"),
            Object(Matching, "REL/m681DLL/kuribo.cpp"),
            Object(Matching, "REL/m681DLL/objectsetup.cpp"),
            Object(Matching, "REL/m681DLL/input.cpp"),
            Object(Matching, "REL/m681DLL/stage.cpp"),
            Object(Matching, "REL/m681DLL/monitor.cpp"),
            Object(Matching, "REL/m681DLL/pipe.cpp"),
            Object(Matching, "REL/m681DLL/player.cpp"),
            Object(Matching, "REL/m681DLL/camera_obj.cpp"),
            Object(Matching, "REL/m681DLL/stand.cpp"),
            Object(Matching, "REL/m681DLL/sound3d.cpp"),
            Object(Matching, "REL/m681DLL/heap.cpp"),
            Object(Matching, "REL/m681DLL/new.cpp"),
            Object(Matching, "REL/m681DLL/camera.cpp"),
            Object(Matching, "REL/m681DLL/camera_ut0.cpp"),
            Object(Matching, "REL/m681DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m681DLL/ctrl_point.cpp"),
            Object(Matching, "REL/m681DLL/chara.cpp"),
            Object(Matching, "REL/m681DLL/chara_motion.cpp"),
            Object(Matching, "REL/m681DLL/debug.cpp"),
            Object(NonMatching, "REL/m681DLL/event.cpp"),
            Object(Matching, "REL/m681DLL/game_object.cpp"),
            Object(Matching, "REL/m681DLL/game_object2.cpp"),
            Object(NonMatching, "REL/m681DLL/game_object_man.cpp"),
            Object(Matching, "REL/m681DLL/divide.cpp"),
            Object(Matching, "REL/m681DLL/free.cpp"),
            Object(Matching, "REL/m681DLL/linknode.cpp"),
            Object(Matching, "REL/m681DLL/minigame_core.cpp"),
            Object(Matching, "REL/m681DLL/model.cpp"),
            Object(Matching, "REL/m681DLL/model_motion.cpp"),
            Object(Matching, "REL/m681DLL/mt19937.cpp"),
            Object(Matching, "REL/m681DLL/p_chara.cpp"),
            Object(Matching, "REL/m681DLL/p_info.cpp"),
            Object(Matching, "REL/m681DLL/random.cpp"),
            Object(Matching, "REL/m681DLL/scene_shadow.cpp"),
            Object(Matching, "REL/m681DLL/startup.cpp"),
            Object(Matching, "REL/m681DLL/subthread.cpp"),
            Object(Matching, "REL/m681DLL/thread.cpp"),
        },
    ),
    Rel(
        "m639DLL",
        objects={
            Object(Matching, "REL/m639DLL/charger.cpp"),
            Object(Matching, "REL/m639DLL/com.cpp"),
            Object(Matching, "REL/m639DLL/game_master.cpp"),
            Object(NonMatching, "REL/m639DLL/spark.cpp"),
            Object(Matching, "REL/m639DLL/judge.cpp"),
            Object(Matching, "REL/m639DLL/objectsetup.cpp"),
            Object(Matching, "REL/m639DLL/camera_obj.cpp"),
            Object(Matching, "REL/m639DLL/gauge.cpp"),
            Object(Matching, "REL/m639DLL/man_map.cpp"),
            Object(NonMatching, "REL/m639DLL/player.cpp"),
            Object(Matching, "REL/m639DLL/sea.cpp"),
            Object(Matching, "REL/m639DLL/shadow.cpp"),
            Object(Matching, "REL/m639DLL/sprite.cpp"),
            Object(Matching, "REL/m639DLL/lighthouse.cpp"),
            Object(NonMatching, "REL/m639DLL/fan.cpp"),
            Object(Matching, "REL/m639DLL/sound3d.cpp"),
            Object(Matching, "REL/m639DLL/heap.cpp"),
            Object(Matching, "REL/m639DLL/new.cpp"),
            Object(Matching, "REL/m639DLL/camera.cpp"),
            Object(Matching, "REL/m639DLL/camera_ut0.cpp"),
            Object(Matching, "REL/m639DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m639DLL/chara.cpp"),
            Object(Matching, "REL/m639DLL/chara_motion.cpp"),
            Object(Matching, "REL/m639DLL/debug.cpp"),
            Object(NonMatching, "REL/m639DLL/event.cpp"),
            Object(Matching, "REL/m639DLL/game_object.cpp"),
            Object(Matching, "REL/m639DLL/game_object2.cpp"),
            Object(NonMatching, "REL/m639DLL/game_object_man.cpp"),
            Object(Matching, "REL/m639DLL/divide.cpp"),
            Object(Matching, "REL/m639DLL/free.cpp"),
            Object(Matching, "REL/m639DLL/linknode.cpp"),
            Object(Matching, "REL/m639DLL/gameobject.cpp"),
            Object(Matching, "REL/m639DLL/minigame_core.cpp"),
            Object(Matching, "REL/m639DLL/model.cpp"),
            Object(Matching, "REL/m639DLL/mt19937.cpp"),
            Object(Matching, "REL/m639DLL/p_chara.cpp"),
            Object(Matching, "REL/m639DLL/p_info.cpp"),
            Object(Matching, "REL/m639DLL/random.cpp"),
            Object(Matching, "REL/m639DLL/startup.cpp"),
            Object(Matching, "REL/m639DLL/subthread.cpp"),
            Object(Matching, "REL/m639DLL/thread.cpp"),
            Object(Matching, "REL/m639DLL/timer.cpp"),
        },
    ),
    Rel(
        "m603DLL",
        objects={
            Object(Matching, "REL/m603DLL/angle.cpp"),
            Object(Matching, "REL/m603DLL/gamemaster.cpp"),
            Object(Matching, "REL/m603DLL/objectsetup.cpp"),
            Object(Matching, "REL/m603DLL/camera_obj.cpp"),
            Object(Matching, "REL/m603DLL/shutter.cpp"),
            Object(Matching, "REL/m603DLL/stage.cpp"),
            Object(Matching, "REL/m603DLL/player.cpp"),
            Object(Matching, "REL/m603DLL/score.cpp"),
            Object(Matching, "REL/m603DLL/zako.cpp"),
            Object(Matching, "REL/m603DLL/zako_obj.cpp"),
            Object(Matching, "REL/m603DLL/ufo.cpp"),
            Object(Matching, "REL/m603DLL/rider.cpp"),
            Object(Matching, "REL/m603DLL/heap.cpp"),
            Object(Matching, "REL/m603DLL/heapsize.cpp"),
            Object(Matching, "REL/m603DLL/new.cpp"),
            Object(Matching, "REL/m603DLL/camera.cpp"),
            Object(Matching, "REL/m603DLL/camera_ut0.cpp"),
            Object(Matching, "REL/m603DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m603DLL/ctrl_point.cpp"),
            Object(Matching, "REL/m603DLL/debug.cpp"),
            Object(NonMatching, "REL/m603DLL/event.cpp"),
            Object(Matching, "REL/m603DLL/game_object.cpp"),
            Object(NonMatching, "REL/m603DLL/game_object_man.cpp"),
            Object(Matching, "REL/m603DLL/divide.cpp"),
            Object(Matching, "REL/m603DLL/free.cpp"),
            Object(Matching, "REL/m603DLL/linknode.cpp"),
            Object(Matching, "REL/m603DLL/gameobject.cpp"),
            Object(Matching, "REL/m603DLL/minigame_core.cpp"),
            Object(Matching, "REL/m603DLL/model.cpp"),
            Object(Matching, "REL/m603DLL/mt19937.cpp"),
            Object(Matching, "REL/m603DLL/random.cpp"),
            Object(Matching, "REL/m603DLL/scene_shadow.cpp"),
            Object(Matching, "REL/m603DLL/startup.cpp"),
            Object(Matching, "REL/m603DLL/subthread.cpp"),
            Object(Matching, "REL/m603DLL/thread.cpp"),
            Object(Matching, "REL/m603DLL/timer.cpp"),
        },
    ),
    Rel(
        "m653DLL",
        objects={
            Object(Matching, "REL/m653DLL/camera_obj.cpp"),
            Object(Matching, "REL/m653DLL/player.cpp"),
            Object(Matching, "REL/m653DLL/com.cpp"),
            Object(Matching, "REL/m653DLL/cart.cpp"),
            Object(Matching, "REL/m653DLL/hit.cpp"),
            Object(Matching, "REL/m653DLL/dossun.cpp"),
            Object(Matching, "REL/m653DLL/winner.cpp"),
            Object(Matching, "REL/m653DLL/world.cpp"),
            Object(Matching, "REL/m653DLL/gamemaster.cpp"),
            Object(Matching, "REL/m653DLL/field.cpp"),
            Object(Matching, "REL/m653DLL/objectsetup.cpp"),
            Object(Matching, "REL/m653DLL/effect.cpp"),
            Object(Matching, "REL/m653DLL/player_table_1vs1.cpp"),
            Object(Matching, "REL/m653DLL/sound3d.cpp"),
            Object(Matching, "REL/m653DLL/heap.cpp"),
            Object(Matching, "REL/m653DLL/new.cpp"),
            Object(Matching, "REL/m653DLL/camera.cpp"),
            Object(Matching, "REL/m653DLL/camera_ut0.cpp"),
            Object(Matching, "REL/m653DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m653DLL/ctrl_point.cpp"),
            Object(Matching, "REL/m653DLL/chara.cpp"),
            Object(Matching, "REL/m653DLL/chara_motion.cpp"),
            Object(Matching, "REL/m653DLL/debug.cpp"),
            Object(NonMatching, "REL/m653DLL/event.cpp"),
            Object(Matching, "REL/m653DLL/event_hm.cpp"),
            Object(Matching, "REL/m653DLL/game_object.cpp"),
            Object(NonMatching, "REL/m653DLL/game_object_man.cpp"),
            Object(Matching, "REL/m653DLL/divide.cpp"),
            Object(Matching, "REL/m653DLL/free.cpp"),
            Object(Matching, "REL/m653DLL/linknode.cpp"),
            Object(Matching, "REL/m653DLL/minigame_core.cpp"),
            Object(Matching, "REL/m653DLL/model.cpp"),
            Object(Matching, "REL/m653DLL/mt19937.cpp"),
            Object(Matching, "REL/m653DLL/particle.cpp"),
            Object(Matching, "REL/m653DLL/plane.cpp"),
            Object(Matching, "REL/m653DLL/p_chara.cpp"),
            Object(Matching, "REL/m653DLL/p_info.cpp"),
            Object(Matching, "REL/m653DLL/random.cpp"),
            Object(Matching, "REL/m653DLL/scene_shadow.cpp"),
            Object(Matching, "REL/m653DLL/sphere.cpp"),
            Object(Matching, "REL/m653DLL/startup.cpp"),
            Object(Matching, "REL/m653DLL/subthread.cpp"),
            Object(Matching, "REL/m653DLL/thread.cpp"),
            Object(Matching, "REL/m653DLL/timer.cpp"),
        },
    ),
    Rel(
        "m655DLL",
        objects={
            Object(NonMatching, "REL/m655DLL/haze.cpp"),
            Object(Matching, "REL/m655DLL/com.cpp"),
            Object(Matching, "REL/m655DLL/gamemaster.cpp"),
            Object(Matching, "REL/m655DLL/goal.cpp"),
            Object(Matching, "REL/m655DLL/heiho.cpp"),
            Object(Matching, "REL/m655DLL/icon.cpp"),
            Object(Matching, "REL/m655DLL/objectsetup.cpp"),
            Object(Matching, "REL/m655DLL/camera_obj.cpp"),
            Object(Matching, "REL/m655DLL/man_map.cpp"),
            Object(NonMatching, "REL/m655DLL/player.cpp"),
            Object(Matching, "REL/m655DLL/rope.cpp"),
            Object(Matching, "REL/m655DLL/player_table_1vs1.cpp"),
            Object(Matching, "REL/m655DLL/sound3d.cpp"),
            Object(Matching, "REL/m655DLL/heap.cpp"),
            Object(Matching, "REL/m655DLL/new.cpp"),
            Object(Matching, "REL/m655DLL/camera.cpp"),
            Object(Matching, "REL/m655DLL/camera_ut0.cpp"),
            Object(Matching, "REL/m655DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m655DLL/ctrl_point.cpp"),
            Object(Matching, "REL/m655DLL/chara.cpp"),
            Object(Matching, "REL/m655DLL/chara_motion.cpp"),
            Object(Matching, "REL/m655DLL/debug.cpp"),
            Object(NonMatching, "REL/m655DLL/event.cpp"),
            Object(Matching, "REL/m655DLL/event_hm.cpp"),
            Object(Matching, "REL/m655DLL/game_object.cpp"),
            Object(Matching, "REL/m655DLL/game_object2.cpp"),
            Object(NonMatching, "REL/m655DLL/game_object_man.cpp"),
            Object(Matching, "REL/m655DLL/divide.cpp"),
            Object(Matching, "REL/m655DLL/free.cpp"),
            Object(Matching, "REL/m655DLL/linknode.cpp"),
            Object(Matching, "REL/m655DLL/gameobject.cpp"),
            Object(Matching, "REL/m655DLL/minigame_core.cpp"),
            Object(Matching, "REL/m655DLL/model.cpp"),
            Object(Matching, "REL/m655DLL/model_motion.cpp"),
            Object(Matching, "REL/m655DLL/mt19937.cpp"),
            Object(Matching, "REL/m655DLL/p_chara.cpp"),
            Object(Matching, "REL/m655DLL/p_info.cpp"),
            Object(Matching, "REL/m655DLL/random.cpp"),
            Object(Matching, "REL/m655DLL/scene_shadow.cpp"),
            Object(Matching, "REL/m655DLL/sphere.cpp"),
            Object(Matching, "REL/m655DLL/startup.cpp"),
            Object(Matching, "REL/m655DLL/subthread.cpp"),
            Object(Matching, "REL/m655DLL/thread.cpp"),
            Object(Matching, "REL/m655DLL/timer.cpp"),
        },
    ),
    Rel(
        "m671DLL",
        objects={
            Object(Matching, "REL/m671DLL/hit_obj.cpp"),
            Object(Matching, "REL/m671DLL/com.cpp"),
            Object(Matching, "REL/m671DLL/effect.cpp"),
            Object(Matching, "REL/m671DLL/ball.cpp"),
            Object(Matching, "REL/m671DLL/world.cpp"),
            Object(Matching, "REL/m671DLL/gamemaster.cpp"),
            Object(Matching, "REL/m671DLL/field.cpp"),
            Object(Matching, "REL/m671DLL/boss.cpp"),
            Object(Matching, "REL/m671DLL/objectsetup.cpp"),
            Object(Matching, "REL/m671DLL/camera_obj.cpp"),
            Object(Matching, "REL/m671DLL/sky.cpp"),
            Object(Matching, "REL/m671DLL/player.cpp"),
            Object(Matching, "REL/m671DLL/sound3d.cpp"),
            Object(Matching, "REL/m671DLL/heap.cpp"),
            Object(Matching, "REL/m671DLL/new.cpp"),
            Object(Matching, "REL/m671DLL/com_pad.cpp"),
            Object(Matching, "REL/m671DLL/camera.cpp"),
            Object(NonMatching, "REL/m671DLL/event.cpp"),
            Object(Matching, "REL/m671DLL/event_hm.cpp"),
            Object(Matching, "REL/m671DLL/game_object.cpp"),
            Object(Matching, "REL/m671DLL/game_object2.cpp"),
            Object(NonMatching, "REL/m671DLL/game_object_man.cpp"),
            Object(Matching, "REL/m671DLL/divide.cpp"),
            Object(Matching, "REL/m671DLL/free.cpp"),
            Object(Matching, "REL/m671DLL/linknode.cpp"),
            Object(Matching, "REL/m671DLL/minigame_core.cpp"),
            Object(Matching, "REL/m671DLL/model.cpp"),
            Object(Matching, "REL/m671DLL/model_motion.cpp"),
            Object(Matching, "REL/m671DLL/mt19937.cpp"),
            Object(Matching, "REL/m671DLL/particle.cpp"),
            Object(Matching, "REL/m671DLL/random.cpp"),
            Object(Matching, "REL/m671DLL/startup.cpp"),
            Object(Matching, "REL/m671DLL/subthread.cpp"),
            Object(Matching, "REL/m671DLL/thread.cpp"),
        },
    ),
    Rel(
        "m672DLL",
        objects={
            Object(Matching, "REL/m672DLL/hit.cpp"),
            Object(Matching, "REL/m672DLL/com.cpp"),
            Object(Matching, "REL/m672DLL/effect.cpp"),
            Object(Matching, "REL/m672DLL/world.cpp"),
            Object(Matching, "REL/m672DLL/gamemaster.cpp"),
            Object(Matching, "REL/m672DLL/statue.cpp"),
            Object(Matching, "REL/m672DLL/referee.cpp"),
            Object(Matching, "REL/m672DLL/shadow.cpp"),
            Object(Matching, "REL/m672DLL/enemy.cpp"),
            Object(Matching, "REL/m672DLL/objectsetup.cpp"),
            Object(Matching, "REL/m672DLL/camera_obj.cpp"),
            Object(Matching, "REL/m672DLL/gate.cpp"),
            Object(Matching, "REL/m672DLL/player.cpp"),
            Object(Matching, "REL/m672DLL/dust.cpp"),
            Object(Matching, "REL/m672DLL/sound3d.cpp"),
            Object(Matching, "REL/m672DLL/heap.cpp"),
            Object(Matching, "REL/m672DLL/new.cpp"),
            Object(Matching, "REL/m672DLL/com_pad.cpp"),
            Object(Matching, "REL/m672DLL/camera.cpp"),
            Object(NonMatching, "REL/m672DLL/event.cpp"),
            Object(Matching, "REL/m672DLL/event_hm.cpp"),
            Object(Matching, "REL/m672DLL/game_object.cpp"),
            Object(Matching, "REL/m672DLL/game_object2.cpp"),
            Object(NonMatching, "REL/m672DLL/game_object_man.cpp"),
            Object(Matching, "REL/m672DLL/divide.cpp"),
            Object(Matching, "REL/m672DLL/free.cpp"),
            Object(Matching, "REL/m672DLL/linknode.cpp"),
            Object(Matching, "REL/m672DLL/minigame_core.cpp"),
            Object(Matching, "REL/m672DLL/model.cpp"),
            Object(Matching, "REL/m672DLL/model_motion.cpp"),
            Object(Matching, "REL/m672DLL/mt19937.cpp"),
            Object(Matching, "REL/m672DLL/particle.cpp"),
            Object(Matching, "REL/m672DLL/random.cpp"),
            Object(Matching, "REL/m672DLL/startup.cpp"),
            Object(Matching, "REL/m672DLL/subthread.cpp"),
            Object(Matching, "REL/m672DLL/thread.cpp"),
            Object(Matching, "REL/m672DLL/timer.cpp"),
        },
    ),
    Rel(
        "m673DLL",
        objects={
            Object(Matching, "REL/m673DLL/hit.cpp"),
            Object(Matching, "REL/m673DLL/vec.cpp"),
            Object(Matching, "REL/m673DLL/com.cpp"),
            Object(Matching, "REL/m673DLL/flame.cpp"),
            Object(Matching, "REL/m673DLL/world.cpp"),
            Object(Matching, "REL/m673DLL/gamemaster.cpp"),
            Object(Matching, "REL/m673DLL/com_info.cpp"),
            Object(Matching, "REL/m673DLL/marker.cpp"),
            Object(Matching, "REL/m673DLL/boss.cpp"),
            Object(Matching, "REL/m673DLL/light.cpp"),
            Object(Matching, "REL/m673DLL/objectsetup.cpp"),
            Object(Matching, "REL/m673DLL/camera_obj.cpp"),
            Object(Matching, "REL/m673DLL/dark.cpp"),
            Object(Matching, "REL/m673DLL/player.cpp"),
            Object(Matching, "REL/m673DLL/dust.cpp"),
            Object(Matching, "REL/m673DLL/sound3d.cpp"),
            Object(Matching, "REL/m673DLL/heap.cpp"),
            Object(Matching, "REL/m673DLL/new.cpp"),
            Object(Matching, "REL/m673DLL/com_pad.cpp"),
            Object(Matching, "REL/m673DLL/camera.cpp"),
            Object(Matching, "REL/m673DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m673DLL/debug.cpp"),
            Object(NonMatching, "REL/m673DLL/event.cpp"),
            Object(Matching, "REL/m673DLL/event_hm.cpp"),
            Object(Matching, "REL/m673DLL/game_object.cpp"),
            Object(Matching, "REL/m673DLL/game_object2.cpp"),
            Object(NonMatching, "REL/m673DLL/game_object_man.cpp"),
            Object(Matching, "REL/m673DLL/divide.cpp"),
            Object(Matching, "REL/m673DLL/free.cpp"),
            Object(Matching, "REL/m673DLL/linknode.cpp"),
            Object(Matching, "REL/m673DLL/minigame_core.cpp"),
            Object(Matching, "REL/m673DLL/model.cpp"),
            Object(Matching, "REL/m673DLL/model_motion.cpp"),
            Object(Matching, "REL/m673DLL/mt19937.cpp"),
            Object(Matching, "REL/m673DLL/particle.cpp"),
            Object(Matching, "REL/m673DLL/random.cpp"),
            Object(Matching, "REL/m673DLL/startup.cpp"),
            Object(Matching, "REL/m673DLL/subthread.cpp"),
            Object(Matching, "REL/m673DLL/thread.cpp"),
            Object(Matching, "REL/m673DLL/timer.cpp"),
        },
    ),
    Rel(
        "m634DLL",
        objects={
            Object(Matching, "REL/m634DLL/act_player.cpp"),
            Object(Matching, "REL/m634DLL/hit.cpp"),
            Object(Matching, "REL/m634DLL/com.cpp"),
            Object(Matching, "REL/m634DLL/screen.cpp"),
            Object(Matching, "REL/m634DLL/sparkle.cpp"),
            Object(Matching, "REL/m634DLL/world.cpp"),
            Object(Matching, "REL/m634DLL/gamemaster.cpp"),
            Object(Matching, "REL/m634DLL/com_info.cpp"),
            Object(Matching, "REL/m634DLL/furniture.cpp"),
            Object(Matching, "REL/m634DLL/objectsetup.cpp"),
            Object(Matching, "REL/m634DLL/camera_obj.cpp"),
            Object(Matching, "REL/m634DLL/door.cpp"),
            Object(Matching, "REL/m634DLL/dust.cpp"),
            Object(Matching, "REL/m634DLL/sound3d.cpp"),
            Object(Matching, "REL/m634DLL/heap.cpp"),
            Object(Matching, "REL/m634DLL/new.cpp"),
            Object(Matching, "REL/m634DLL/com_pad.cpp"),
            Object(Matching, "REL/m634DLL/camera.cpp"),
            Object(NonMatching, "REL/m634DLL/event.cpp"),
            Object(Matching, "REL/m634DLL/event_hm.cpp"),
            Object(Matching, "REL/m634DLL/game_object.cpp"),
            Object(Matching, "REL/m634DLL/game_object2.cpp"),
            Object(NonMatching, "REL/m634DLL/game_object_man.cpp"),
            Object(Matching, "REL/m634DLL/divide.cpp"),
            Object(Matching, "REL/m634DLL/free.cpp"),
            Object(Matching, "REL/m634DLL/linknode.cpp"),
            Object(Matching, "REL/m634DLL/minigame_core.cpp"),
            Object(Matching, "REL/m634DLL/model.cpp"),
            Object(Matching, "REL/m634DLL/mt19937.cpp"),
            Object(Matching, "REL/m634DLL/random.cpp"),
            Object(Matching, "REL/m634DLL/startup.cpp"),
            Object(Matching, "REL/m634DLL/subthread.cpp"),
            Object(Matching, "REL/m634DLL/thread.cpp"),
            Object(Matching, "REL/m634DLL/timer.cpp"),
        },
    ),
    Rel(
        "mgmbattledll",
        objects={
            Object(Matching, "REL/mgmbattledll/movie.c"),
            Object(Matching, "REL/mgmbattledll/window.c"),
            Object(Matching, "REL/mgmbattledll/stage.c"),
            Object(NonMatching, "REL/mgmbattledll/player.c"),
            Object(Matching, "REL/mgmbattledll/main.c"),
        },
    ),
    Rel(
        "m611DLL",
        objects={
            Object(Matching, "REL/m611DLL/angle.cpp"),
            Object(Matching, "REL/m611DLL/fish.cpp"),
            Object(Matching, "REL/m611DLL/gamemaster.cpp"),
            Object(Matching, "REL/m611DLL/bird.cpp"),
            Object(Matching, "REL/m611DLL/objectsetup.cpp"),
            Object(Matching, "REL/m611DLL/camera_obj.cpp"),
            Object(Matching, "REL/m611DLL/water.cpp"),
            Object(Matching, "REL/m611DLL/stage.cpp"),
            Object(Matching, "REL/m611DLL/effect.cpp"),
            Object(NonMatching, "REL/m611DLL/player.cpp"),
            Object(Matching, "REL/m611DLL/score.cpp"),
            Object(Matching, "REL/m611DLL/watereff.cpp"),
            Object(Matching, "REL/m611DLL/treasure.cpp"),
            Object(Matching, "REL/m611DLL/sound3d.cpp"),
            Object(Matching, "REL/m611DLL/heap.cpp"),
            Object(Matching, "REL/m611DLL/heapsize.cpp"),
            Object(Matching, "REL/m611DLL/new.cpp"),
            Object(Matching, "REL/m611DLL/camera.cpp"),
            Object(Matching, "REL/m611DLL/camera_ut0.cpp"),
            Object(Matching, "REL/m611DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m611DLL/ctrl_point.cpp"),
            Object(Matching, "REL/m611DLL/debug.cpp"),
            Object(NonMatching, "REL/m611DLL/event.cpp"),
            Object(Matching, "REL/m611DLL/game_object.cpp"),
            Object(NonMatching, "REL/m611DLL/game_object_man.cpp"),
            Object(Matching, "REL/m611DLL/divide.cpp"),
            Object(Matching, "REL/m611DLL/free.cpp"),
            Object(Matching, "REL/m611DLL/linknode.cpp"),
            Object(Matching, "REL/m611DLL/gameobject.cpp"),
            Object(Matching, "REL/m611DLL/minigame_core.cpp"),
            Object(Matching, "REL/m611DLL/model.cpp"),
            Object(Matching, "REL/m611DLL/mt19937.cpp"),
            Object(Matching, "REL/m611DLL/p_info.cpp"),
            Object(Matching, "REL/m611DLL/random.cpp"),
            Object(Matching, "REL/m611DLL/scene_shadow.cpp"),
            Object(Matching, "REL/m611DLL/startup.cpp"),
            Object(Matching, "REL/m611DLL/subthread.cpp"),
            Object(Matching, "REL/m611DLL/thread.cpp"),
            Object(Matching, "REL/m611DLL/timer.cpp"),
        },
    ),
    Rel(
        "m605DLL",
        objects={
            Object(Matching, "REL/m605DLL/objectsetup.cpp"),
            Object(Matching, "REL/m605DLL/world.cpp"),
            Object(Matching, "REL/m605DLL/gamemaster.cpp"),
            Object(Matching, "REL/m605DLL/ball.cpp"),
            Object(Matching, "REL/m605DLL/camera_obj.cpp"),
            Object(Matching, "REL/m605DLL/effect.cpp"),
            Object(Matching, "REL/m605DLL/stage.cpp"),
            Object(Matching, "REL/m605DLL/obstacle.cpp"),
            Object(Matching, "REL/m605DLL/state.cpp"),
            Object(NonMatching, "REL/m605DLL/player.cpp"),
            Object(Matching, "REL/m605DLL/com.cpp"),
            Object(Matching, "REL/m605DLL/torch.cpp"),
            Object(Matching, "REL/m605DLL/sound3d.cpp"),
            Object(Matching, "REL/m605DLL/heap.cpp"),
            Object(Matching, "REL/m605DLL/new.cpp"),
            Object(Matching, "REL/m605DLL/camera.cpp"),
            Object(Matching, "REL/m605DLL/camera_ut0.cpp"),
            Object(Matching, "REL/m605DLL/camera_ut1.cpp"),
            Object(Matching, "REL/m605DLL/ctrl_point.cpp"),
            Object(Matching, "REL/m605DLL/chara.cpp"),
            Object(Matching, "REL/m605DLL/chara_motion.cpp"),
            Object(Matching, "REL/m605DLL/debug.cpp"),
            Object(NonMatching, "REL/m605DLL/event.cpp"),
            Object(Matching, "REL/m605DLL/event_hm.cpp"),
            Object(Matching, "REL/m605DLL/game_object.cpp"),
            Object(NonMatching, "REL/m605DLL/game_object_man.cpp"),
            Object(Matching, "REL/m605DLL/hu_archive.cpp"),
            Object(Matching, "REL/m605DLL/divide.cpp"),
            Object(Matching, "REL/m605DLL/free.cpp"),
            Object(Matching, "REL/m605DLL/linknode.cpp"),
            Object(Matching, "REL/m605DLL/gameobject.cpp"),
            Object(Matching, "REL/m605DLL/minigame_core.cpp"),
            Object(Matching, "REL/m605DLL/misc_diff_deg.cpp"),
            Object(Matching, "REL/m605DLL/misc_rotarc.cpp"),
            Object(Matching, "REL/m605DLL/model.cpp"),
            Object(Matching, "REL/m605DLL/mt19937.cpp"),
            Object(Matching, "REL/m605DLL/octtree.cpp"),
            Object(Matching, "REL/m605DLL/octtree_debug.cpp"),
            Object(Matching, "REL/m605DLL/octtree_man.cpp"),
            Object(Matching, "REL/m605DLL/particle.cpp"),
            Object(Matching, "REL/m605DLL/plane.cpp"),
            Object(Matching, "REL/m605DLL/p_chara.cpp"),
            Object(Matching, "REL/m605DLL/p_info.cpp"),
            Object(Matching, "REL/m605DLL/random.cpp"),
            Object(Matching, "REL/m605DLL/scene_shadow.cpp"),
            Object(Matching, "REL/m605DLL/sphere.cpp"),
            Object(Matching, "REL/m605DLL/startup.cpp"),
            Object(Matching, "REL/m605DLL/subthread.cpp"),
            Object(Matching, "REL/m605DLL/thread.cpp"),
            Object(NonMatching, "REL/m605DLL/tri_colli.cpp"),
        },
    ),
    Rel(
        "m628DLL",
        objects={
            Object(NonMatching, "REL/m628DLL/act_player.cpp"),
            Object(Matching, "REL/m628DLL/hit.cpp"),
            Object(Matching, "REL/m628DLL/com.cpp"),
            Object(Matching, "REL/m628DLL/effect.cpp"),
            Object(Matching, "REL/m628DLL/world.cpp"),
            Object(Matching, "REL/m628DLL/gamemaster.cpp"),
            Object(Matching, "REL/m628DLL/com_info.cpp"),
            Object(Matching, "REL/m628DLL/light.cpp"),
            Object(Matching, "REL/m628DLL/objectsetup.cpp"),
            Object(Matching, "REL/m628DLL/camera_obj.cpp"),
            Object(Matching, "REL/m628DLL/lever.cpp"),
            Object(Matching, "REL/m628DLL/light_player.cpp"),
            Object(Matching, "REL/m628DLL/sound3d.cpp"),
            Object(Matching, "REL/m628DLL/heap.cpp"),
            Object(Matching, "REL/m628DLL/new.cpp"),
            Object(Matching, "REL/m628DLL/com_pad.cpp"),
            Object(Matching, "REL/m628DLL/camera.cpp"),
            Object(Matching, "REL/m628DLL/chara.cpp"),
            Object(Matching, "REL/m628DLL/chara_motion.cpp"),
            Object(NonMatching, "REL/m628DLL/event.cpp"),
            Object(Matching, "REL/m628DLL/event_hm.cpp"),
            Object(Matching, "REL/m628DLL/game_object.cpp"),
            Object(Matching, "REL/m628DLL/game_object2.cpp"),
            Object(NonMatching, "REL/m628DLL/game_object_man.cpp"),
            Object(Matching, "REL/m628DLL/divide.cpp"),
            Object(Matching, "REL/m628DLL/free.cpp"),
            Object(Matching, "REL/m628DLL/linknode.cpp"),
            Object(Matching, "REL/m628DLL/minigame_core.cpp"),
            Object(Matching, "REL/m628DLL/model.cpp"),
            Object(Matching, "REL/m628DLL/mt19937.cpp"),
            Object(Matching, "REL/m628DLL/p_chara.cpp"),
            Object(Matching, "REL/m628DLL/p_info.cpp"),
            Object(Matching, "REL/m628DLL/random.cpp"),
            Object(Matching, "REL/m628DLL/startup.cpp"),
            Object(Matching, "REL/m628DLL/subthread.cpp"),
            Object(Matching, "REL/m628DLL/thread.cpp"),
            Object(Matching, "REL/m628DLL/timer.cpp"),
        },
    ),
    Rel(
        "mdbankdll",
        objects={
            Object(NonMatching, "REL/mdbankdll/mdbank.c"),
            Object(Matching, "REL/mdbankdll/effect.c"),
        },
    ),
    Rel(
        "mdpresultdll",
        objects={
            Object(NonMatching, "REL/mdpresultdll/mdpresult.c"),
            Object(NonMatching, "REL/mdpresultdll/effect.c"),
        },
    ),
    Rel(
        "mdpartydll",
        objects={
            Object(NonMatching, "REL/mdpartydll/mdparty.c"),
        },
    ),
    Rel(
        "mdseldll",
        objects={
            Object(NonMatching, "REL/mdseldll/mdsel.c"),
        },
    ),
    Rel(
        "fileseldll",
        objects={
            Object(Matching, "REL/fileseldll/filesel.c"),
            Object(Matching, "REL/fileseldll/filename.c"),
            Object(NonMatching, "REL/fileseldll/saveload.c"),
        },
    ),
    Rel(
        "motchkDll",
        objects={
            Object(Matching, "REL/motchkDll/motchk.c"),
        },
    ),
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress and write progress.json
    config.progress_each_module = args.verbose
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
