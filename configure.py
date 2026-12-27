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

# fmt: off

import argparse
import sys
from os import walk
from os.path import join as joinpath
from pathlib import Path
from typing import List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
RSPE01_00 = "RSPE01_00"  # USA, Revision 0
RSPE01_01 = "RSPE01_01"  # USA, Revision 1

VERSIONS = [
    RSPE01_00,
    RSPE01_01,
]
DEFAULT_VERSION = VERSIONS.index(RSPE01_01)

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
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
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
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Extra flags for clangd parser
config.extra_clang_flags = [
    "-Iinclude/MSL/internal",  # Allow clangd to see internal MSL headers
    "-Wno-invalid-offsetof",   # Silence non-POD offsetof
    "-fshort-wchar",           # Force wide characters as 16-bit
    "-DRP_DEBUG",              # Expand debug features in IDEs
    "-DEGG_DEBUG",             # Expand debug features in IDEs
    "-DNW4R_DEBUG",            # Expand debug features in IDEs
]


def find_directories(root_path: str, recursive: bool) -> list[str]:
    found = [root_path]

    for dirpath, dirnames, _ in walk(root_path):
        found += [joinpath(dirpath, x) for x in dirnames]

        if not recursive:
            break

    return found


# Add BTE directories
config.extra_clang_flags.extend([
    f"-isystem{x}" for x in
    find_directories("include/revolution/BTE", recursive=True)
])


# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.ninja_path = args.ninja
config.sjiswrap_path = args.sjiswrap
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-1"
config.compilers_tag = "20250812"
config.dtk_tag = "v1.7.1"
config.objdiff_tag = "v3.4.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.0-beta.5"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-i include",
    "-i include/MSL",
    "-i include/MSL/internal",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
    "-DNW4R_BIG_ENDIAN",
    "-ir include/revolution/BTE",  # thanks broadcom...
    "-DREVOLUTION",  # BTE changes
]

# Debug flags
if args.debug:
    cflags_base.extend([
        "-sym dwarf-2",
        "-DDEBUG",
        "-DNW4R_DEBUG",
        "-DEGG_DEBUG",
        "-DRP_DEBUG",
    ])
else:
    if config.non_matching:
        cflags_base.extend([
            "-DNDEBUG",
            "-DNW4R_PRODUCT",
            "-DEGG_RELEASE",
            "-DRP_PRODUCT",
        ])
    else:
        cflags_base.extend([
            "-DNDEBUG",
            "-DNW4R_DISABLE_MAPFILE",
            "-DEGG_RELEASE",
            "-DRP_PRODUCT",
        ])

        # USA, Rev 0 enables the exception handler
        cflags_base.append({
            RSPE01_00: "-DNW4R_RELEASE",
            RSPE01_01: "-DNW4R_PRODUCT",
        }[config.version])

        cflags_base.append({
            RSPE01_00: "-DNW4R_VERSION=0",
            RSPE01_01: "-DNW4R_VERSION=20070608",
        }[config.version])

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

cflags_pedantic = [
    "-w unused",
    "-w missingreturn",
    "-w hidevirtual",
    "-w filecaps",
    "-w sysfilecaps",
    "-w tokenpasting",
    "-w impl_float2int",
    '-pragma "warn_no_explicit_virtual on"',
    "-w err",
]

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-fp_contract off",
    "-D_IEEE_LIBM",
]

# MetroTRK flags
cflags_trk = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-inline deferred",
    "-sdata 0",
]

# NW4R utility library flags
cflags_libnw4r_ut = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R effect library flags
cflags_libnw4r_ef = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R math library flags
cflags_libnw4r_math = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R sound library flags
cflags_libnw4r_snd = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R 3D graphics library flags
cflags_libnw4r_g3d = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R layout library flags
cflags_libnw4r_lyt = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R debug library flags
# TODO(texline) verify this
cflags_libnw4r_db = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R RFL extension flags
cflags_libnw4r_g3d_scnrfl = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract on",
    "-use_lmw_stmw on",
    "-inline deferred",
    "-i include/nw4r",
]

# EGG flags
cflags_egg = [
    *cflags_base,
    # *cflags_pedantic,
    "-enc SJIS",
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-i include/nw4r",
    "-ir include/egg",  # TODO(kiwi) remove after refactor
]

# RVL SDK flags
cflags_rvl = [
    *cflags_base,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
]

# RVLFaceLib flags
cflags_rfl = [
    *cflags_base,
    "-enc SJIS",
    "-fp_contract off",
    "-Cpp_exceptions on",
    "-ipa file",
]

# homeButtonMiniLib flags
cflags_hbm = [
    *cflags_base,
    *cflags_pedantic,
    "-sdata 0",
    "-sdata2 0",
    "-enc SJIS",
    "-lang c++",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
    "-i include/homeButtonMiniLib",
]

# RP flags
cflags_rp = [
    *cflags_base,
    *cflags_pedantic,
    "-DPACK_SPORTS",
    "-enc SJIS",
    "-inline deferred",
    "-fp_contract on",
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-i include/nw4r",
    "-ir include/egg",  # TODO(kiwi) remove after refactor
    "-i include/Pack",
]

# RP flags (include precompiled header)
cflags_rp_pch = [
    *cflags_rp,
    "-prefix SportsPack.mch",
]

config.linker_version = {
    "RSPE01_00": "GC/3.0a5",
    "RSPE01_01": "GC/3.0a5.2",
}[config.version]


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.precompiled_headers = [
    {
        "source": "SportsPack.pch",
        "mw_version": config.linker_version,
        "cflags": ["-lang=c++", *cflags_rp],
    },
]
config.libs = [
    {
        "lib": "libnw4r_ut",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_ut,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/ut/ut_list.cpp"),
            Object(Matching, "nw4r/ut/ut_LinkList.cpp"),
            Object(Matching, "nw4r/ut/ut_binaryFileFormat.cpp"),
            Object(Matching, "nw4r/ut/ut_CharStrmReader.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/ut/ut_TagProcessorBase.cpp"),
            Object(Matching, "nw4r/ut/ut_IOStream.cpp"),
            Object(Matching, "nw4r/ut/ut_FileStream.cpp"),
            Object(Matching, "nw4r/ut/ut_DvdFileStream.cpp"),
            Object(Matching, "nw4r/ut/ut_DvdLockedFileStream.cpp"),
            Object(Matching, "nw4r/ut/ut_NandFileStream.cpp"),
            Object(Matching, "nw4r/ut/ut_LockedCache.cpp"),
            Object(Matching, "nw4r/ut/ut_Font.cpp"),
            Object(Matching, "nw4r/ut/ut_RomFont.cpp"),
            Object(Matching, "nw4r/ut/ut_ResFontBase.cpp"),
            Object(Matching, "nw4r/ut/ut_ResFont.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/ut/ut_CharWriter.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/ut/ut_TextWriterBase.cpp"),
        ]
    },
    {
        "lib": "libnw4r_ef",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_ef,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(MatchingFor(RSPE01_01), "nw4r/ef/ef_draworder.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/ef/ef_effect.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/ef/ef_effectsystem.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/ef/ef_emitter.cpp"),
            Object(NonMatching, "nw4r/ef/ef_animcurve.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_particle.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_particlemanager.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_resource.cpp"),
            Object(Matching, "nw4r/ef/ef_util.cpp"),
            Object(Matching, "nw4r/ef/ef_handle.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/ef/ef_emitterform.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/ef/ef_creationqueue.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/ef/emform/ef_emform.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_point.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_line.cpp"),
            Object(NonMatching, "nw4r/ef/emform/ef_disc.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_sphere.cpp"),
            Object(NonMatching, "nw4r/ef/emform/ef_cylinder.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_torus.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_cube.cpp"),
            Object(Matching, "nw4r/ef/drawstrategy/ef_drawstrategybuilder.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/drawstrategy/ef_drawstrategyimpl.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/drawstrategy/ef_drawbillboardstrategy.cpp"),
            Object(NonMatching, "nw4r/ef/drawstrategy/ef_drawdirectionalstrategy.cpp"),
            Object(NonMatching, "nw4r/ef/drawstrategy/ef_drawfreestrategy.cpp"),
            Object(Matching, "nw4r/ef/drawstrategy/ef_drawlinestrategy.cpp"),
            Object(Matching, "nw4r/ef/drawstrategy/ef_drawpointstrategy.cpp"),
            Object(NonMatching, "nw4r/ef/drawstrategy/ef_drawstripestrategy.cpp"),
            Object(NonMatching, "nw4r/ef/drawstrategy/ef_drawsmoothstripestrategy.cpp"),
            Object(Matching, "nw4r/ef/ef_res_emitter_ac.cpp"),
            Object(Matching, "nw4r/ef/ef_res_animcurve_ac.cpp"),
        ]
    },
    {
        "lib": "libnw4r_math",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_math,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/math/math_arithmetic.cpp"),
            Object(Matching, "nw4r/math/math_triangular.cpp"),
            Object(Matching, "nw4r/math/math_types.cpp"),
            Object(Matching, "nw4r/math/math_geometry.cpp"),
        ]
    },

    {
        "lib": "libnw4r_snd",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_snd,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/snd/snd_AnimSound.cpp"),
            Object(Matching, "nw4r/snd/snd_AxManager.cpp"),
            Object(Matching, "nw4r/snd/snd_AxVoice.cpp"),
            Object(Matching, "nw4r/snd/snd_AxVoiceManager.cpp"),
            Object(Matching, "nw4r/snd/snd_AxfxImpl.cpp"),
            Object(Matching, "nw4r/snd/snd_Bank.cpp"),
            Object(Matching, "nw4r/snd/snd_BankFile.cpp"),
            Object(Matching, "nw4r/snd/snd_BasicPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_BasicSound.cpp"),
            Object(Matching, "nw4r/snd/snd_Channel.cpp"),
            Object(Matching, "nw4r/snd/snd_DisposeCallbackManager.cpp"),
            Object(Matching, "nw4r/snd/snd_DvdSoundArchive.cpp"),
            Object(Matching, "nw4r/snd/snd_EnvGenerator.cpp"),
            Object(Matching, "nw4r/snd/snd_ExternalSoundPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_FrameHeap.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/snd/snd_FxChorus.cpp"),
            Object(Matching, "nw4r/snd/snd_FxDelay.cpp"),
            Object(Matching, "nw4r/snd/snd_FxReverbHi.cpp"),
            Object(Matching, "nw4r/snd/snd_FxReverbHiDpl2.cpp"),
            Object(Matching, "nw4r/snd/snd_InstancePool.cpp"),
            Object(Matching, "nw4r/snd/snd_Lfo.cpp"),
            Object(Matching, "nw4r/snd/snd_MemorySoundArchive.cpp"),
            Object(Matching, "nw4r/snd/snd_MidiSeqPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_MmlParser.cpp"),
            Object(Matching, "nw4r/snd/snd_MmlSeqTrack.cpp"),
            Object(Matching, "nw4r/snd/snd_MmlSeqTrackAllocator.cpp"),
            Object(Matching, "nw4r/snd/snd_NandSoundArchive.cpp"),
            Object(Matching, "nw4r/snd/snd_RemoteSpeaker.cpp"),
            Object(Matching, "nw4r/snd/snd_RemoteSpeakerManager.cpp"),
            Object(Matching, "nw4r/snd/snd_SeqFile.cpp"),
            Object(Matching, "nw4r/snd/snd_SeqPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_SeqSound.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/snd/snd_SeqSoundHandle.cpp"),
            Object(Matching, "nw4r/snd/snd_SeqTrack.cpp"),
            Object(Matching, "nw4r/snd/snd_Sound3DActor.cpp"),
            Object(Matching, "nw4r/snd/snd_Sound3DListener.cpp"),
            Object(Matching, "nw4r/snd/snd_Sound3DManager.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundActor.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundArchive.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundArchiveFile.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundArchiveLoader.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundArchivePlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundHandle.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/snd/snd_SoundHeap.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundStartable.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundSystem.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundThread.cpp"),
            Object(Matching, "nw4r/snd/snd_StrmChannel.cpp"),
            Object(Matching, "nw4r/snd/snd_StrmFile.cpp"),
            Object(Matching, "nw4r/snd/snd_StrmPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_StrmSound.cpp"),
            Object(Matching, "nw4r/snd/snd_StrmSoundHandle.cpp"),
            Object(Matching, "nw4r/snd/snd_Task.cpp"),
            Object(Matching, "nw4r/snd/snd_TaskManager.cpp"),
            Object(Matching, "nw4r/snd/snd_TaskThread.cpp"),
            Object(Matching, "nw4r/snd/snd_Voice.cpp"),
            Object(Matching, "nw4r/snd/snd_VoiceManager.cpp"),
            Object(Matching, "nw4r/snd/snd_Util.cpp"),
            Object(Matching, "nw4r/snd/snd_WaveFile.cpp"),
            Object(Matching, "nw4r/snd/snd_WaveSound.cpp"),
            Object(Matching, "nw4r/snd/snd_WaveSoundHandle.cpp"),
            Object(Matching, "nw4r/snd/snd_WsdFile.cpp"),
            Object(Matching, "nw4r/snd/snd_WsdPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_adpcm.cpp"),
        ]
    },
    {
        "lib": "libnw4r_g3d",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_g3d,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/g3d/res/g3d_rescommon.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resdict.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resfile.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resmdl.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resshp.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_restev.cpp", mw_version="GC/3.0a5.2"),
            Object(Matching, "nw4r/g3d/res/g3d_resmat.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resvtx.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_restex.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resnode.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanm.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmvis.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmclr.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmtexpat.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmtexsrt.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/g3d/res/g3d_resanmchr.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_reslightset.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmamblight.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmlight.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmfog.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmcamera.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmscn.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmshp.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmvis.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmclr.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmtexpat.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmtexsrt.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmchr.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmshp.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmscn.cpp"),
            Object(Matching, "nw4r/g3d/g3d_obj.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmobj.cpp"),
            Object(Matching, "nw4r/g3d/platform/g3d_gpu.cpp"),
            Object(Matching, "nw4r/g3d/platform/g3d_tmem.cpp"),
            Object(Matching, "nw4r/g3d/platform/g3d_cpu.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/g3d/g3d_state.cpp"),
            Object(Matching, "nw4r/g3d/g3d_draw1mat1shp.cpp"),
            Object(Matching, "nw4r/g3d/g3d_calcview.cpp"),
            Object(Matching, "nw4r/g3d/g3d_dcc.cpp"),
            Object(Matching, "nw4r/g3d/g3d_workmem.cpp"),
            Object(Matching, "nw4r/g3d/g3d_calcworld.cpp"),
            Object(Matching, "nw4r/g3d/g3d_draw.cpp"),
            Object(Matching, "nw4r/g3d/g3d_camera.cpp"),
            Object(Matching, "nw4r/g3d/g3d_basic.cpp"),
            Object(Matching, "nw4r/g3d/g3d_maya.cpp"),
            Object(Matching, "nw4r/g3d/g3d_xsi.cpp"),
            Object(Matching, "nw4r/g3d/g3d_3dsmax.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/g3d/g3d_scnobj.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/g3d/g3d_scnroot.cpp"),
            Object(Matching, "nw4r/g3d/g3d_scnmdlsmpl.cpp"),
            Object(Matching, "nw4r/g3d/g3d_scnmdl.cpp"),
            Object(Matching, "nw4r/g3d/g3d_calcmaterial.cpp"),
            Object(Matching, "nw4r/g3d/g3d_init.cpp"),
            Object(Matching, "nw4r/g3d/g3d_scnmdl1mat1shp.cpp"),
            Object(Matching, "nw4r/g3d/g3d_scnproc.cpp"),
            Object(Matching, "nw4r/g3d/g3d_fog.cpp"),
            Object(Matching, "nw4r/g3d/g3d_light.cpp"),
            Object(Matching, "nw4r/g3d/g3d_calcvtx.cpp"),
        ]
    },
    {
        "lib": "libnw4r_lyt",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_lyt,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/lyt/lyt_init.cpp"),
            Object(Matching, "nw4r/lyt/lyt_pane.cpp"),
            Object(Matching, "nw4r/lyt/lyt_group.cpp"),
            Object(Matching, "nw4r/lyt/lyt_layout.cpp"),
            Object(Matching, "nw4r/lyt/lyt_picture.cpp"),
            Object(Matching, "nw4r/lyt/lyt_textBox.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_window.cpp"),
            Object(Matching, "nw4r/lyt/lyt_bounding.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_material.cpp"),
            Object(Matching, "nw4r/lyt/lyt_texMap.cpp"),
            Object(Matching, "nw4r/lyt/lyt_drawInfo.cpp"),
            Object(MatchingFor(RSPE01_01), "nw4r/lyt/lyt_animation.cpp"),
            Object(Matching, "nw4r/lyt/lyt_resourceAccessor.cpp"),
            Object(Matching, "nw4r/lyt/lyt_arcResourceAccessor.cpp"),
            Object(Matching, "nw4r/lyt/lyt_common.cpp"),
        ]
    },
    {
        "lib": "libnw4r_db",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_db,
        "progress_category": "nw4r",
        "objects": [
            Object(Matching, "nw4r/db/db_directPrint.cpp"),
            Object(Matching, "nw4r/db/db_console.cpp"),
            Object(Matching, "nw4r/db/db_exception.cpp"),
        ]
    },
    {
        "lib": "libnw4r_g3d_scnrfl",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_g3d_scnrfl,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/g3d/g3d_scnrfl.cpp"),
        ],
    },
    {
        "lib": "egg",
        "mw_version": config.linker_version,
        "cflags": cflags_egg,
        "progress_category": "egg",  # str | List[str]
        "objects": [
            Object(Matching, "egg/gfxe/eggShadowTextureManager.cpp"),
            Object(Matching, "egg/gfxe/eggStateGX.cpp"),
            Object(Matching, "egg/gfxe/eggTextureBuffer.cpp"),
            Object(Matching, "egg/gfxe/eggAnalizeDL.cpp"),
            Object(Matching, "egg/gfxe/eggCapTexture.cpp"),
            Object(NonMatching, "egg/gfxe/eggCpuTexture.cpp"),
            Object(Matching, "egg/gfxe/eggDrawGX.cpp"),
            Object(NonMatching, "egg/gfxe/eggDrawPathBase.cpp"),
            Object(NonMatching, "egg/gfxe/eggDrawPathBloom.cpp"),
            Object(NonMatching, "egg/gfxe/eggDrawPathDOF.cpp"),
            Object(Matching, "egg/gfxe/eggDrawPathHDR.cpp"),
            Object(NonMatching, "egg/gfxe/eggDrawPathShadowVolume.cpp"),
            Object(NonMatching, "egg/gfxe/eggDrawPathXluSnap.cpp"),
            Object(Matching, "egg/gfxe/eggFog.cpp"),
            Object(Matching, "egg/gfxe/eggFogManager.cpp"),
            Object(NonMatching, "egg/gfxe/eggG3DUtility.cpp"),
            Object(Matching, "egg/gfxe/eggGfxEngine.cpp"),
            Object(NonMatching, "egg/gfxe/eggLightManager.cpp"),
            Object(NonMatching, "egg/gfxe/eggLightTexture.cpp"),
            Object(NonMatching, "egg/gfxe/eggLightTextureManager.cpp"),
            Object(NonMatching, "egg/gfxe/eggModelBoundingInfo.cpp"),
            Object(NonMatching, "egg/gfxe/eggModelEx.cpp"),
            Object(Matching, "egg/gfxe/eggModelSnapshot.cpp"),
            Object(Matching, "egg/gfxe/eggPostEffectBase.cpp"),
            Object(NonMatching, "egg/gfxe/eggPostEffectBlur.cpp"),
            Object(NonMatching, "egg/gfxe/eggPostEffectBlurGather.cpp"),
            Object(NonMatching, "egg/gfxe/eggPostEffectBlurSimple.cpp"),
            Object(Matching, "egg/gfxe/eggPostEffectHDR.cpp"),
            Object(NonMatching, "egg/gfxe/eggPostEffectMask.cpp"),
            Object(Matching, "egg/gfxe/eggPostEffectSimple.cpp"),
            Object(Matching, "egg/gfxe/eggScnRootEx.cpp"),
            Object(Matching, "egg/gfxe/eggScreen.cpp"),
            Object(NonMatching, "egg/gfxe/eggShadowTexture.cpp"),
            Object(Matching, "egg/gfxe/eggIScnProc.cpp"),
            Object(Matching, "egg/gfxe/eggScnRenderer.cpp"),
            Object(NonMatching, "egg/gfxe/eggLightObject.cpp"),
            Object(NonMatching, "egg/gfxe/eggPostEffectMaskDOF.cpp"),
            Object(NonMatching, "egg/gfxe/eggScreenEffectBase.cpp"),
            Object(NonMatching, "egg/gfxe/eggFrustum.cpp"),
            Object(Matching, "egg/gfxe/eggGXUtility.cpp"),
            Object(Matching, "egg/gfxe/eggIDrawGX.cpp"),
            Object(NonMatching, "egg/gfx/eggDrawHelper.cpp"),
            Object(NonMatching, "egg/gfx/eggProjection.cpp"),
            Object(Matching, "egg/prim/eggAssert.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(NonMatching, "egg/geom/eggPlane.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "egg/math/eggMath.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "egg/math/eggMatrix.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "egg/math/eggQuat.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "egg/math/eggVector.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "egg/core/eggExpHeap.cpp"),
            Object(Matching, "egg/core/eggFrmHeap.cpp"),
            Object(Matching, "egg/core/eggHeap.cpp"),
            Object(Matching, "egg/core/eggAllocator.cpp"),
            Object(Matching, "egg/core/eggThread.cpp"),
            Object(Matching, "egg/core/eggSystem.cpp"),
            Object(Matching, "egg/core/eggTaskThread.cpp"),
            Object(Matching, "egg/core/eggGraphicsFifo.cpp"),
            Object(Matching, "egg/core/eggColorFader.cpp"),
            Object(Matching, "egg/core/eggSceneManager.cpp"),
            Object(NonMatching, "egg/core/eggController.cpp"),
            Object(MatchingFor(RSPE01_01), "egg/core/eggStream.cpp"),
            Object(Matching, "egg/core/eggDisplay.cpp"),
            Object(MatchingFor(RSPE01_01), "egg/core/eggVideo.cpp"),
            Object(Matching, "egg/core/eggXfb.cpp"),
            Object(Matching, "egg/core/eggXfbManager.cpp"),
            Object(Matching, "egg/core/eggDvdRipper.cpp"),
            Object(Matching, "egg/core/eggDvdFile.cpp"),
            Object(Matching, "egg/core/eggScene.cpp"),
            Object(MatchingFor(RSPE01_01), "egg/core/eggProcessMeter.cpp"),
            Object(Matching, "egg/core/eggDisposer.cpp"),
            Object(Matching, "egg/core/eggArchive.cpp"),
            Object(Matching, "egg/core/eggDecomp.cpp"),
            Object(Matching, "egg/core/eggAsyncDisplay.cpp"),
            Object(Matching, "egg/core/eggCntFile.cpp"),
            Object(Matching, "egg/audio/eggAudioArcPlayerMgr.cpp"),
            Object(Matching, "egg/audio/eggAudioExpMgr.cpp"),
            Object(MatchingFor(RSPE01_01), "egg/audio/eggAudioFxMgr.cpp"),
            Object(Matching, "egg/audio/eggAudioHeapMgr.cpp"),
            Object(Matching, "egg/audio/eggAudioMgr.cpp"),
            Object(Matching, "egg/audio/eggAudio3DActor.cpp"),
            Object(Matching, "egg/audio/eggAudioSystem.cpp"),
            Object(Matching, "egg/util/eggMsgRes.cpp"),
            Object(Matching, "egg/util/eggEffect.cpp"),
            Object(Matching, "egg/util/eggException.cpp"),
        ],
    },
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(Matching, "runtime/__mem.c"),
            Object(Matching, "runtime/__va_arg.c"),
            Object(NonMatching, "runtime/global_destructor_chain.c"),
            Object(NonMatching, "runtime/NMWException.c"),
            Object(Matching, "runtime/ptmf.c"),
            Object(Matching, "runtime/runtime.c"),
            Object(Matching, "runtime/__init_cpp_exceptions.cpp"),
            Object(Matching, "runtime/Gecko_ExceptionPPC.c"),
            Object(Matching, "runtime/GCN_mem_alloc.c"),
        ],
    },
    {
        "lib": "MSL_C",
        "mw_version": "GC/3.0a3",
        "cflags": cflags_runtime,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(NonMatching, "MSL/alloc.c"),
            Object(NonMatching, "MSL/ansi_files.c"),
            Object(NonMatching, "MSL/ansi_fp.c"),
            Object(NonMatching, "MSL/arith.c"),
            Object(NonMatching, "MSL/buffer_io.c"),
            Object(NonMatching, "MSL/direct_io.c"),
            Object(NonMatching, "MSL/errno.c"),
            Object(NonMatching, "MSL/file_io.c"),
            Object(NonMatching, "MSL/FILE_POS.c"),
            Object(NonMatching, "MSL/locale.c"),
            Object(NonMatching, "MSL/mbstring.c"),
            Object(NonMatching, "MSL/mem.c"),
            Object(NonMatching, "MSL/mem_funcs.c"),
            Object(NonMatching, "MSL/math_api.c"),
            Object(NonMatching, "MSL/misc_io.c"),
            Object(NonMatching, "MSL/printf.c"),
            Object(NonMatching, "MSL/rand.c"),
            Object(NonMatching, "MSL/scanf.c"),
            Object(NonMatching, "MSL/string.c"),
            Object(NonMatching, "MSL/strtold.c"),
            Object(NonMatching, "MSL/strtoul.c"),
            Object(NonMatching, "MSL/wctype.c"),
            Object(NonMatching, "MSL/wmem.c"),
            Object(NonMatching, "MSL/wprintf.c"),
            Object(NonMatching, "MSL/wstring.c"),
            Object(NonMatching, "MSL/wchar_io.c"),
            Object(NonMatching, "MSL/uart_console_io_gcn.c"),
            Object(NonMatching, "MSL/abort_exit_ppc_eabi.c"),
            Object(NonMatching, "MSL/math_sun.c"),
            Object(NonMatching, "MSL/math_float.c"),
            Object(NonMatching, "MSL/extras.c"),
            Object(Matching, "MSL/float.c"),
            Object(Matching, "MSL/e_acos.c"),
            Object(Matching, "MSL/e_asin.c"),
            Object(Matching, "MSL/e_atan2.c"),
            Object(Matching, "MSL/e_fmod.c"),
            Object(Matching, "MSL/e_pow.c"),
            Object(Matching, "MSL/e_rem_pio2.c"),
            Object(Matching, "MSL/k_cos.c"),
            Object(Matching, "MSL/k_rem_pio2.c"),
            Object(Matching, "MSL/k_sin.c"),
            Object(Matching, "MSL/k_tan.c"),
            Object(Matching, "MSL/s_atan.c"),
            Object(Matching, "MSL/s_ceil.c"),
            Object(Matching, "MSL/s_copysign.c"),
            Object(Matching, "MSL/s_cos.c"),
            Object(Matching, "MSL/s_floor.c"),
            Object(Matching, "MSL/s_frexp.c"),
            Object(Matching, "MSL/s_ldexp.c"),
            Object(Matching, "MSL/s_modf.c"),
            Object(Matching, "MSL/s_sin.c"),
            Object(Matching, "MSL/s_tan.c"),
            Object(Matching, "MSL/w_acos.c"),
            Object(Matching, "MSL/w_asin.c"),
            Object(Matching, "MSL/w_atan2.c"),
            Object(Matching, "MSL/w_fmod.c"),
            Object(Matching, "MSL/w_pow.c"),
            Object(Matching, "MSL/e_sqrt.c"),
            Object(Matching, "MSL/math_ppc.c"),
            Object(Matching, "MSL/w_sqrt.c"),
        ],
    },
    {
        "lib": "MetroTRK",
        "mw_version": "GC/2.7",
        "cflags": cflags_trk,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(NonMatching, "MetroTRK/debugger/Portable/mainloop.c"),
            Object(Matching, "MetroTRK/debugger/Portable/nubevent.c"),
            Object(NonMatching, "MetroTRK/debugger/Portable/nubinit.c"),
            Object(Matching, "MetroTRK/debugger/Portable/msg.c"),
            Object(Matching, "MetroTRK/debugger/Portable/msgbuf.c"),
            Object(NonMatching, "MetroTRK/debugger/Portable/serpoll.c"),
            Object(NonMatching, "MetroTRK/debugger/Os/dolphin/usr_put.c"),
            Object(Matching, "MetroTRK/debugger/Portable/dispatch.c"),
            Object(NonMatching, "MetroTRK/debugger/Portable/msghndlr.c"),
            Object(NonMatching, "MetroTRK/debugger/Portable/support.c"),
            Object(Matching, "MetroTRK/debugger/Portable/mutex_TRK.c"),
            Object(NonMatching, "MetroTRK/debugger/Portable/notify.c"),
            Object(NonMatching, "MetroTRK/debugger/Processor/flush_cache.c"),
            Object(NonMatching, "MetroTRK/debugger/Portable/mem_TRK.c"),
            Object(NonMatching, "MetroTRK/debugger/Portable/string_TRK.c"),
            Object(NonMatching, "MetroTRK/debugger/Processor/targimpl.c"),
            Object(NonMatching, "MetroTRK/debugger/Processor/targsupp.c"),
            Object(NonMatching, "MetroTRK/debugger/Processor/mpc_7xx_603e.c"),
            Object(NonMatching, "MetroTRK/debugger/Export/mslsupp.c"),
            Object(NonMatching, "MetroTRK/debugger/Processor/__exception.c"),
            Object(NonMatching, "MetroTRK/debugger/Os/dolphin/dolphin_trk.c"),
            Object(NonMatching, "MetroTRK/debugger/Portable/main_TRK.c"),
            Object(NonMatching, "MetroTRK/debugger/Os/dolphin/dolphin_trk_glue.c"),
            Object(NonMatching, "MetroTRK/debugger/Os/dolphin/targcont.c"),
            Object(NonMatching, "MetroTRK/debugger/Os/dolphin/target_options.c"),
            Object(NonMatching, "MetroTRK/debugger/Os/dolphin/UDP_Stubs.c"),
            Object(NonMatching, "MetroTRK/gamedev/main.c"),
            Object(NonMatching, "MetroTRK/gamedev/CircleBuffer.c"),
            Object(NonMatching, "MetroTRK/gamedev/MWCriticalSection_gc.c"),
        ],
    },
    {
        "lib": "RVL_SDK",
        "mw_version": config.linker_version,
        "cflags": cflags_rvl,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(NonMatching, "revolution/NdevExi2AD/DebuggerDriver.c"),
            Object(Matching, "revolution/NdevExi2AD/exi2.c"),
            Object(NonMatching, "revolution/KPAD/KPAD.c"),
            Object(Matching, "revolution/PAD/Pad.c"),
            Object(NonMatching, "revolution/WPAD/WPAD.c"),
            Object(NonMatching, "revolution/WPAD/WPADHIDParser.c"),
            Object(NonMatching, "revolution/WPAD/WPADEncrypt.c"),
            Object(NonMatching, "revolution/WPAD/WPADMem.c"),
            Object(Matching, "revolution/WPAD/debug_msg.c"),
            Object(Matching, "revolution/EUART/euart.c"),
            Object(Matching, "revolution/EXI/EXIBios.c",
                   extra_cflags=["-schedule off"]),
            Object(Matching, "revolution/EXI/EXIUart.c"),
            Object(Matching, "revolution/EXI/EXICommon.c"),
            Object(Matching, "revolution/FS/fs.c"),
            Object(NonMatching, "revolution/GX/GXInit.c"),
            Object(NonMatching, "revolution/GX/GXFifo.c"),
            Object(Matching, "revolution/GX/GXAttr.c"),
            Object(NonMatching, "revolution/GX/GXMisc.c"),
            Object(Matching, "revolution/GX/GXGeometry.c"),
            Object(NonMatching, "revolution/GX/GXFrameBuf.c"),
            Object(Matching, "revolution/GX/GXLight.c"),
            Object(NonMatching, "revolution/GX/GXTexture.c"),
            Object(Matching, "revolution/GX/GXBump.c"),
            Object(NonMatching, "revolution/GX/GXTev.c"),
            Object(Matching, "revolution/GX/GXPixel.c"),
            Object(Matching, "revolution/GX/GXDraw.c"),
            Object(Matching, "revolution/GX/GXDisplayList.c"),
            Object(Matching, "revolution/GX/GXTransform.c"),
            Object(NonMatching, "revolution/GX/GXPerf.c"),
            Object(Matching, "revolution/IPC/ipcMain.c"),
            Object(Matching, "revolution/IPC/ipcclt.c"),
            Object(Matching, "revolution/IPC/memory.c"),
            Object(Matching, "revolution/IPC/ipcProfile.c"),
            Object(Matching, "revolution/MEM/mem_heapCommon.c"),
            Object(NonMatching, "revolution/MEM/mem_expHeap.c"),
            Object(Matching, "revolution/MEM/mem_frameHeap.c"),
            Object(Matching, "revolution/MEM/mem_allocator.c"),
            Object(Matching, "revolution/MEM/mem_list.c"),
            Object(NonMatching, "revolution/MTX/mtx.c"),
            Object(Matching, "revolution/MTX/mtxvec.c"),
            Object(Matching, "revolution/MTX/mtx44.c"),
            Object(Matching, "revolution/MTX/vec.c"),
            Object(Matching, "revolution/MTX/quat.c"),
            Object(Matching, "revolution/NAND/nand.c"),
            Object(Matching, "revolution/NAND/NANDOpenClose.c"),
            Object(Matching, "revolution/NAND/NANDCore.c"),
            Object(Matching, "revolution/NAND/NANDCheck.c"),
            Object(Matching, "revolution/OS/OS.c"),
            Object(Matching, "revolution/OS/OSAlarm.c"),
            Object(Matching, "revolution/OS/OSAlloc.c"),
            Object(Matching, "revolution/OS/OSArena.c"),
            Object(Matching, "revolution/OS/OSAudioSystem.c"),
            Object(Matching, "revolution/OS/OSCache.c"),
            Object(Matching, "revolution/OS/OSContext.c"),
            Object(Matching, "revolution/OS/OSError.c"),
            Object(Matching, "revolution/OS/OSExec.c"),
            Object(Matching, "revolution/OS/OSFatal.c"),
            Object(Matching, "revolution/OS/OSFont.c"),
            Object(Matching, "revolution/OS/OSInterrupt.c"),
            Object(Matching, "revolution/OS/OSLink.c"),
            Object(Matching, "revolution/OS/OSMessage.c"),
            Object(Matching, "revolution/OS/OSMemory.c"),
            Object(Matching, "revolution/OS/OSMutex.c"),
            Object(Matching, "revolution/OS/OSReset.c"),
            Object(Matching, "revolution/OS/OSRtc.c"),
            Object(Matching, "revolution/OS/OSSync.c"),
            Object(Matching, "revolution/OS/OSThread.c"),
            Object(Matching, "revolution/OS/OSTime.c"),
            Object(Matching, "revolution/OS/OSUtf.c"),
            Object(Matching, "revolution/OS/OSIpc.c"),
            Object(Matching, "revolution/OS/OSStateTM.c"),
            Object(Matching, "revolution/OS/__start.c"),
            Object(Matching, "revolution/OS/OSPlayRecord.c"),
            Object(Matching, "revolution/OS/OSStateFlags.c"),
            Object(Matching, "revolution/OS/OSNet.c"),
            Object(NonMatching, "revolution/OS/__ppc_eabi_init.c"),
            Object(MatchingFor(RSPE01_01), "revolution/SC/scsystem.c"),
            Object(Matching, "revolution/SC/scapi.c"),
            Object(Matching, "revolution/SC/scapi_prdinfo.c"),
            Object(Matching, "revolution/USB/usb.c"),
            Object(NonMatching, "revolution/VI/vi.c"),
            Object(NonMatching, "revolution/VI/i2c.c"),
            Object(NonMatching, "revolution/VI/vi3in1.c"),
            Object(Matching, "revolution/WUD/WUD.c"),
            Object(Matching, "revolution/WUD/WUDHidHost.c"),
            Object(Matching, "revolution/WUD/debug_msg.c"),
            Object(Matching, "revolution/AI/ai.c"),
            Object(Matching, "revolution/ARC/arc.c"),
            Object(Matching, "revolution/AX/AX.c"),
            Object(Matching, "revolution/AX/AXAlloc.c"),
            Object(Matching, "revolution/AX/AXAux.c"),
            Object(Matching, "revolution/AX/AXCL.c"),
            Object(Matching, "revolution/AX/AXOut.c"),
            Object(Matching, "revolution/AX/AXSPB.c"),
            Object(Matching, "revolution/AX/AXVPB.c"),
            Object(Matching, "revolution/AX/AXComp.c"),
            Object(Matching, "revolution/AX/DSPCode.c"),
            Object(Matching, "revolution/AX/AXProf.c"),
            Object(Matching, "revolution/AXFX/AXFXReverbHi.c"),
            Object(Matching, "revolution/AXFX/AXFXReverbHiDpl2.c"),
            Object(NonMatching, "revolution/AXFX/AXFXReverbHiExp.c"),
            Object(NonMatching, "revolution/AXFX/AXFXReverbHiExpDpl2.c"),
            Object(Matching, "revolution/AXFX/AXFXDelay.c"),
            Object(Matching, "revolution/AXFX/AXFXChorus.c"),
            Object(NonMatching, "revolution/AXFX/AXFXChorusExp.c"),
            Object(Matching, "revolution/AXFX/AXFXLfoTable.c"),
            Object(Matching, "revolution/AXFX/AXFXSrcCoef.c"),
            Object(Matching, "revolution/AXFX/AXFXHooks.c"),
            Object(Matching, "revolution/BASE/PPCArch.c"),
            Object(NonMatching, "revolution/BTE/bte_unsplit.o"),
            Object(Matching, "revolution/DB/db.c"),
            Object(Matching, "revolution/DSP/dsp.c"),
            Object(Matching, "revolution/DSP/dsp_debug.c"),
            Object(Matching, "revolution/DSP/dsp_task.c"),
            Object(Matching, "revolution/DVD/dvdfs.c"),
            Object(MatchingFor(RSPE01_01), "revolution/DVD/dvd.c"),
            Object(Matching, "revolution/DVD/dvdqueue.c"),
            Object(Matching, "revolution/DVD/dvderror.c"),
            Object(Matching, "revolution/DVD/dvdidutils.c"),
            Object(Matching, "revolution/DVD/dvdFatal.c"),
            Object(Matching, "revolution/DVD/dvd_broadway.c"),
            Object(NonMatching, "revolution/SI/SIBios.c"),
            Object(Matching, "revolution/SI/SISamplingRate.c"),
            Object(Matching, "revolution/TPL/TPL.c"),
            Object(Matching, "revolution/WENC/wenc.c"),
            Object(NonMatching, "revolution/CNT/cnt.c"),
            Object(Matching, "revolution/ESP/esp.c"),
            Object(Matching, "revolution/NET/nettime.c"),
            Object(NonMatching, "revolution/NET/NETVersion.c"),
            Object(NonMatching, "revolution/NWC24/NWC24StdApi.c"),
            Object(Matching, "revolution/NWC24/NWC24FileApi.c"),
            Object(Matching, "revolution/NWC24/NWC24Config.c"),
            Object(Matching, "revolution/NWC24/NWC24Utils.c"),
            Object(Matching, "revolution/NWC24/NWC24Manage.c"),
            Object(Matching, "revolution/NWC24/NWC24MsgObj.c"),
            Object(NonMatching, "revolution/NWC24/NWC24MBoxCtrl.c"),
            Object(NonMatching, "revolution/NWC24/NWC24Mime.c"),
            Object(Matching, "revolution/NWC24/NWC24Parser.c"),
            Object(NonMatching, "revolution/NWC24/NWC24MsgCommit.c"),
            Object(Matching, "revolution/NWC24/NWC24Schedule.c"),
            Object(NonMatching, "revolution/NWC24/NWC24DateParser.c"),
            Object(Matching, "revolution/NWC24/NWC24FriendList.c"),
            Object(Matching, "revolution/NWC24/NWC24SecretFList.c"),
            Object(Matching, "revolution/NWC24/NWC24Time.c"),
            Object(Matching, "revolution/NWC24/NWC24Ipc.c"),
            Object(Matching, "revolution/NWC24/NWC24Download.c"),
            Object(Matching, "revolution/NWC24/NWC24System.c"),
            Object(Matching, "revolution/VF/pf_clib.c"),
            Object(Matching, "revolution/VF/pf_code.c"),
            Object(Matching, "revolution/VF/pf_service.c"),
            Object(Matching, "revolution/VF/pf_str.c"),
            Object(Matching, "revolution/VF/pf_w_clib.c"),
            Object(Matching, "revolution/VF/pf_driver.c"),
            Object(Matching, "revolution/VF/pdm_bpb.c"),
            Object(Matching, "revolution/VF/pdm_disk.c"),
            Object(Matching, "revolution/VF/pdm_partition.c"),
            Object(Matching, "revolution/VF/pdm_mbr.c"),
            Object(Matching, "revolution/VF/pdm_dskmng.c"),
            Object(Matching, "revolution/VF/pf_cache.c"),
            Object(Matching, "revolution/VF/pf_cluster.c"),
            Object(Matching, "revolution/VF/pf_dir.c"),
            Object(NonMatching, "revolution/VF/pf_entry.c"),
            Object(NonMatching, "revolution/VF/pf_entry_iterator.c"),
            Object(Matching, "revolution/VF/pf_fat.c"),
            Object(Matching, "revolution/VF/pf_fat12.c"),
            Object(Matching, "revolution/VF/pf_fat16.c"),
            Object(Matching, "revolution/VF/pf_fat32.c"),
            Object(Matching, "revolution/VF/pf_fatfs.c"),
            Object(Matching, "revolution/VF/pf_file.c"),
            Object(NonMatching, "revolution/VF/pf_path.c"),
            Object(Matching, "revolution/VF/pf_sector.c"),
            Object(Matching, "revolution/VF/pf_volume.c"),
            Object(NonMatching, "revolution/VF/pf_cp932.c"),
            Object(Matching, "revolution/VF/pf_api_util.c"),
            Object(Matching, "revolution/VF/pf_attach.c"),
            Object(Matching, "revolution/VF/pf_detach.c"),
            Object(Matching, "revolution/VF/pf_errnum.c"),
            Object(Matching, "revolution/VF/pf_fclose.c"),
            Object(Matching, "revolution/VF/pf_finfo.c"),
            Object(Matching, "revolution/VF/pf_fopen.c"),
            Object(Matching, "revolution/VF/pf_fread.c"),
            Object(Matching, "revolution/VF/pf_fseek.c"),
            Object(Matching, "revolution/VF/pf_fwrite.c"),
            Object(Matching, "revolution/VF/pf_getdev.c"),
            Object(Matching, "revolution/VF/pf_init_prfile2.c"),
            Object(Matching, "revolution/VF/pf_remove.c"),
            Object(Matching, "revolution/VF/pf_unmount.c"),
            Object(Matching, "revolution/VF/pf_filelock.c"),
            Object(Matching, "revolution/VF/pf_system.c"),
            Object(Matching, "revolution/VF/d_vf.c"),
            Object(NonMatching, "revolution/VF/d_vf_sys.c"),
            Object(NonMatching, "revolution/VF/d_hash.c"),
            Object(Matching, "revolution/VF/d_time.c"),
            Object(Matching, "revolution/VF/d_common.c"),
            Object(NonMatching, "revolution/VF/nand_drv.c"),
            Object(Matching, "revolution/VF/sd_drv.c"),
        ],
    },
    {
        "lib": "RVLFaceLib",
        "mw_version": config.linker_version,
        "cflags": cflags_rfl,
        "progress_category": "rfl",  # str | List[str]
        "objects": [
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_System.c"),
            Object(Matching, "RVLFaceLib/RFL_NANDLoader.c"),
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_NANDAccess.c"),
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_Model.c"),
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_MakeTex.c"),
            Object(Matching, "RVLFaceLib/RFL_Icon.c"),
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_HiddenDatabase.c"),
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_Database.c"),
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_Controller.c"),
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_MiddleDatabase.c"),
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_MakeRandomFace.c"),
            Object(Matching, "RVLFaceLib/RFL_DefaultDatabase.c"),
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_DataUtility.c"),
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_NWC24.c"),
            Object(MatchingFor(RSPE01_01), "RVLFaceLib/RFL_Format.c"),
        ],
    },
    {
        "lib": "homebuttonMiniLib",
        "mw_version": config.linker_version,
        "cflags": cflags_hbm,
        "progress_category": "hbm",  # str | List[str]
        "objects": [
            Object(Matching, "homebuttonMiniLib/HBMBase.cpp"),
            Object(Matching, "homebuttonMiniLib/HBMAnmController.cpp"),
            Object(Matching, "homebuttonMiniLib/HBMFrameController.cpp"),
            Object(Matching, "homebuttonMiniLib/HBMGUIManager.cpp"),
            Object(Matching, "homebuttonMiniLib/HBMController.cpp"),
            Object(Matching, "homebuttonMiniLib/HBMRemoteSpk.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "kernel",  # str | List[str]
        "objects": [
            Object(Matching, "main.cpp"),
            Object(Matching, "Pack/RPKernel/IRPSysHostIOSocket.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysHostIOSocketManager.cpp"),
            Object(Matching, "Pack/RPKernel/RP_DEBUG_STUB_0.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysTextWriter.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysMessage.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysKokeshi.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysKokeshiManager.cpp"),
            Object(Matching, "Pack/RPKernel/RP_DEBUG_STUB_1.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysEffectMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysEffectBase.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysLayout.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysFrameCtrl.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysEffectCreator.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysWideTextWriter.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLytAnmObj.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLytResAccessor.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysLytTextBox.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysLytBounding.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysFile.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysAvatar.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysMessageWinMgr.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysLytPicture.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysTagProcessor.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysController.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysKokeshiIcon.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiGenInfo.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiLocation.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiOverloadInfo.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysMiddleDBGenInfo.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysMiddleDB.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLytAllocator.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLytDynamicAnm.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiIterater.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysCursorDrawMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysStringUtility.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysCoreconDB.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysPauseMenu.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysSystemWinMgr.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysHomeMenuMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysOfficialDB.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLytWindow.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysConKokeStore.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysConKokeStoreManager.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysAppMiiManager.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysPairingMgr.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysControllerMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysNwc24Manager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPKernel/RPSysParticleManager.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "system",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPSystem/RPSysSystem.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSysSceneCreator.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSysScene.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysRenderMode.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSysSceneMgr.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysProjectLocal.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysGameConfig.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSysTagParms.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSysLoadScene.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSysDrawScene.cpp"),
            Object(NonMatching, "Pack/RPSystem/RPSysResourceManager.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysGameOption.cpp"),
            Object(NonMatching, "Pack/RPSystem/RPSysCommonObject.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSysDvdStatus.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSysSaveDataMgr.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSportsSystemData.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSportsPlayerData.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSysFontManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSysSaveData.cpp"),
            Object(NonMatching, "Pack/RPSystem/RPSysPauseMgr.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPPartySystemData.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPPartyPlayerData.cpp"),
            Object(NonMatching, "Pack/RPSystem/RPSysPlayerMgr.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSystem/RPSysPlayer.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "graphics",  # str | List[str]
        "objects": [
            Object(Matching, "Pack/RPGraphics/RPGrpCamera.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpDrawPathManager.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpLightManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPGraphics/RPGrpModel.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPGraphics/RPGrpModelAnm.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelAnmImplement.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelImplement.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPGraphics/RPGrpModelResManager.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpCpuTexture.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpFog.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpRenderer.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpScreen.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpView.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpViewRender2D.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpViewRender3D.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelScene.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPGraphics/RPGrpDrawPathLightMap.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpModelBoundingInfo.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpDrawPathShadowTexture.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPGraphics/RPGrpShadowTexture.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelMaterial.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelRecord.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPGraphics/RPGrpTexture.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpCaptureTexture.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpFogManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPGraphics/RPGrpProjectionObject.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelRfl.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "audio",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPAudio/RPSndAudioMgr.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPAudio/RPSndSpeakerMgr.cpp"),
            Object(Matching, "Pack/RPAudio/RPSndObject.cpp"),
            Object(Matching, "Pack/RPAudio/RPSndUtility.cpp"),
            Object(Matching, "Pack/RPAudio/RPSndMoveParam.cpp"),
            Object(Matching, "Pack/RPAudio/RPSndHomeMenuArcMgr.cpp"),
            Object(Matching, "Pack/RPAudio/RPSndStaticMgr.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "utility",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPUtility/RPUtlDohMath.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlRigid.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlAccAnalyzer.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlKCol.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlClassBase.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlKColChecker.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlSimpleShadow.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlGameResourceMgr.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlMath.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlModel.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlViewClipper.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlRandom.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlMtx.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlVec.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlMapData.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlShadowVolume.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlObjBase.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlDohCollision.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlDohRigidBody.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlKokeshi.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlResourceManager.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlModelSimpleBase.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlDohGraphSun.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlDohObjBase.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlDohObjMgrBase.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlDohStateMgr.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlModelObjBase.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlMathLib.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlLayoutSimpleInOut.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlDraw.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPUtility/RPUtlLayoutSimpleBase.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlLayoutObjBase.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlLayoutSimpleAnm.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlExcelDataHostIO.cpp"),
            Object(NonMatching, "Pack/RPUtility/RP_DEBUG_STUB_2.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlSequenceBase.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlModelRigid.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlAccComplementer.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtl_801C72A0.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlStableValue.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlReplay.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPUtility/RPUtlLytFrameCursor.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlLytCircleCursor.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlLytButton.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlCollisionBox.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlLoadSaveDataScene.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlVarTable.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "sports",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytPlayerChange.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytPlayerRecord.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsAlphaCtrl.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLayoutButtonMgr.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsAppMiiManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsLytChallenge.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsRenderUtility.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsNwc24Manager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytBwgGlfScorecard.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsLytAButton.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLayoutUtility.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsLytBackButton.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLinerAnimVEC2.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLinerAnimS32.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytABPress.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsPadCommand.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsBuildTimeViewer.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsBodyManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsPackBootScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPlayerSelectScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytMenuFrame.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsKokeshiHead.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsKokeshiMgr.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytRimoconEntry.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsRimoconEntryMgr.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytPlayerSelect.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPlayerSelectMgr.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsNunchukCheckScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPTMenuBgModel.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsLytHandSelect.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsPTUtility.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsStaticMem.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsLytPlayerTag.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsLytPlayerNumSelect.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsPlayerNumSelectMgr.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLogoModel.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsLytPlayAdvice.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPackTitleScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsTrainingMenuScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPhysicalMenuScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPhysicalResultScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPhysicalExplainScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsBaseScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytSkillGraph.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytButton.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLayoutCursorBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsWipeText3D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsMainScene.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsPlayerList.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPlayer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytGameStart.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsCpuData.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytTopMenu.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsResultSequence.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytPlayerIntro.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytVsPlayer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytTrainingExplain.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsLytTrainingMenu.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsSkipAButton.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsFaceChanger.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytTrainingRanking.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytTrainingResult.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytPhysicalMenu.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytPhysicalExplain.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsScore.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsLytReplay.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsMedalScoreData.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsPhysicalMgr.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsTitleBgModel.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsTitleBgCamera.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytTitle.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPSportsCommon/RPSportsPhysicalText.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPhysicalGraph.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytPhysicalResult.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsMailMgr.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "tennis",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsMain.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsConfig.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsRuleBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPlayerMoveWalkBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPlayerMoveBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsAvatarBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsBallPredict.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCtrl.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCtrlPlayer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCtrlCpu.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPlayer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPlayerManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsSwing.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsBall.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsField.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsAvatar.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsRuleMatch.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCameraBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCameraManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCameraNormal.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsSound.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsAudience.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsFrameCtrl.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCameraSelect.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPlayerMoveFixed.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsBallManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCtrlCpuTrainer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsAccAnalyzerServe.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPlayerMoveNormal.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPlayerMoveTraining.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPole.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsRuleRenzoku.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsRuleNeraiuchi.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsDrawManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsObjBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsObjManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPhaseBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsSequenceRenzoku.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsSequenceManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsSequenceNeraiuchi.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsSequenceVs.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsSequenceSelect.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsRuleKabeuchi.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsSequenceKabeuchi.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsWall.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPlayerMoveKabeuchi.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsNet.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsTarget.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCameraPlace.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPlayerMoveSelect.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsLayoutManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsReplay.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCameraReplay.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsServerIcon2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsMiss2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsBallScore2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCameraIntro.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsLytVsScore.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsLytPosSelect.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsLytTrainingPoint.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsLytTrainingRemains.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsLytText.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCameraResult.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPlayerData.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsRacket.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsNameIcon2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCameraDemo.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsDemoCameraCtrl.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsAccAnalyzer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsLytCamera.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsMiiManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsCameraGameSet.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTnsPlayerMoveGameSet.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "baseball",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbSequenceVs.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbBall.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbField.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbAvatar.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbAccAnalyzer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbBatter.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbRemote.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbFielder.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbFielderManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbJudge.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbPitcher.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbCtrl.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbCameraData.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbKCol.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbModelAnm.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbSequenceHomerun.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbSequenceBase.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBsbScene/RPBsbSound3DActor.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBsbScene/RPBsbSoundActor.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbGameText2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbHomerun2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbVsScore2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbFeet2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbResult2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbSpeed2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbCamera.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbMain.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbSequenceManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbLytResult.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBsbScene/RPBsbLytCommon.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBsbScene/RPBsbLytHomerun.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbLytVsGame.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbRunner2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbJudgeSequence.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbSequenceRenzoku.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbSequenceUchiwake.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBsbScene/RPBsbLytAreaHit.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbAreaHit2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbDrawManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbFielderSequence.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBsbScene/RPBsbRunnerManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBsbScene/RPBsbBatterManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbBatting2D.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbLytGameResult.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBsbScene/RPBsbLytPlayerInfo.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbLytGuide.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbLytPitchGuide.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "golf",  # str | List[str]
        "objects": [
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolMain.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolResourceManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCameraManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolModel.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolFieldManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolDrawManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolUtlMtx.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolUtlMtx2.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolUtlVec.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolTree.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolTreeWater.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolTee.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolBall.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolBallManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolCameraBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCameraShot.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolConfig.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolPlayer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolPlayerManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolMath.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolMath2.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolMathTrig.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolKCol.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCameraZoom.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolCameraChanger.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolClub.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolClubManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolKColManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolGlobal.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolString.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolPhaseBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolSequenceDebug.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolSequenceManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolPin.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCourseSelectScene.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolClubSW.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolClubPT.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolBalloon.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolAvatar.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolSwing.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCameraMap.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolTeeObj.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolSky.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolClubIR.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolClubWD.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolViewClipper.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCollision.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolCameraDemo.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolTarget.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolCup.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolSound.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolEffect.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolCameraTilt.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolCameraStatic.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolWind.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolSequenceTarget.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGolLayoutManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolLayoutArg.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolSequenceNearpin.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolSequenceOnepat.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolLytShotInfo.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolLytParts.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolLytScorecard.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolSequenceStroke.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCameraPlace.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCameraPursuit.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolCollisionCone.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolLytExplain.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolTargetPin.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPGolScene/RPGolCameraResult.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolRumble.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "boxing",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxAccAnalyzer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxObjManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxMain.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxBoxer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxField.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxSound3DActor.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxSoundActor.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxGlove.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxEffect.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxPosition.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxCameraBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxCameraNormal.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxCameraChanger.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxSound.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxCameraManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxAudience.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBoxScene/RPBoxMtxBlend.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBoxScene/RPBoxSlowManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxCtrl.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxReplay.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxSandbag.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxBallManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBoxScene/RPBoxMtxComplementer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxSpring.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxPunch.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxMittPattern.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxMtxBlendParts.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxLeg.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxPosture.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxWeave.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBoxScene/RPBox_803048BC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxMiiManager.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBoxScene/RPBoxAvoid.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxCondition.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxStamina.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxDirector.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBoxScene/RPBoxLayoutArg.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBoxScene/RPBoxCombination.cpp"),
            Object(MatchingFor(RSPE01_01), "Pack/RPSports/RPBoxScene/RPBoxLayoutManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxLytFTest.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxLytJudge.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxLytGauge.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxLytExplain.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxCtrlCpu.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxLifeRing.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "bowling",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowSound.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowObjManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowCamera.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowAccAnalyzer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowField.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowPlayer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowResourceManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowCtrl.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLane.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowRigid.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowKColManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowPin.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowBallModel.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowScoreCalc.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowSequenceStandard.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowDirector.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLaneManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowNPC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowNPCManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowNPCPlayer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowPinsetterLane.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowKCol.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowSequenceNagitaoshi.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLaneNagitaoshi.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowCollisionLane.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowPinModelNagitaoshi.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowChallengeDataManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLaneChallenge.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowSequenceChallenge.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowNPCMove.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowWaitPlayer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowRemote.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowPinsetter.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowCameraData.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowSequenceEditor.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowIdleAnm.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowGate.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowNPCBall.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowAudience.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowPinModel.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLayoutManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLytScore.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLytPin.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLytPinNagitaoshi.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLytText.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLytCount.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLytCountNagitaoshi.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLytMoveExplain.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowThrowLine.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowDebugRecord.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowLytPerfect.cpp")
        ],
    },
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
config.progress_categories = [
    ProgressCategory("nw4r", "NW4R"),
    ProgressCategory("egg", "EGG"),
    ProgressCategory("sdk", "RVL SDK"),
    ProgressCategory("rfl", "RVLFaceLib"),
    ProgressCategory("hbm", "homeButtonMiniLib"),

    ProgressCategory("kernel", "RPKernel"),
    ProgressCategory("system", "RPSystem"),
    ProgressCategory("graphics", "RPGraphics"),
    ProgressCategory("audio", "RPAudio"),
    ProgressCategory("utility", "RPUtility"),

    ProgressCategory("sports", "RPSportsCommon"),
    ProgressCategory("tennis", "RPTnsScene"),
    ProgressCategory("baseball", "RPBsbScene"),
    ProgressCategory("golf", "RPGolScene"),
    ProgressCategory("boxing", "RPBoxScene"),
    ProgressCategory("bowling", "RPBowScene"),
]
config.progress_all = False
config.progress_each_module = args.verbose
config.progress_use_fancy = True
config.progress_code_fancy_frac = 2500
config.progress_code_fancy_item = "skill points"
config.progress_data_fancy_frac = 100
config.progress_data_fancy_item = "stamps"

# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)

# fmt: on
