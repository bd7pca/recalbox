################################################################################
#
# cpuinfo
#
################################################################################

CPUINFO_VERSION = 8a1772a0c5c447df2d18edf33ec4603a8c9c04a6
CPUINFO_SITE = https://github.com/pytorch/cpuinfo.git
CPUINFO_SITE_METHOD = git
CPUINFO_INSTALL_STAGING = YES
CPUINFO_LICENSE = BSD2
CPUINFO_LICENSE_FILE = LICENSE

CPUINFO_CONF_OPTS  = -DCMAKE_BUILD_TYPE=Release
CPUINFO_CONF_OPTS += -DBUILD_SHARED_LIBS=FALSE
CPUINFO_CONF_OPTS += -DCPUINFO_BUILD_BENCHMARKS=OFF
CPUINFO_CONF_OPTS += -DCPUINFO_BUILD_UNIT_TESTS=OFF
CPUINFO_CONF_OPTS += -DCPUINFO_BUILD_MOCK_TESTS=OFF

CPUINFO_CONF_ENV += LDFLAGS=-lpthread

$(eval $(cmake-package))
