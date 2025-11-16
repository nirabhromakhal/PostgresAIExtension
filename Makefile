EXTENSION = gen_query_extension
MODULE_big = gen_query_extension
OBJS = gen_query_extension.o
DATA = gen_query_extension--1.0.0.sql gen_query_extension.control

# Append to existing CPPFLAGS reported by pg_config
PG_CPPFLAGS += -fPIC \
-I/home/nirabhro/Projects/ai-sdk-cpp/include \
-I/home/nirabhro/Projects/ai-sdk-cpp/third_party/nlohmann_json_patched/include \
-DAI_SDK_HAS_OPENAI=1

# Additional libs to link
SHLIB_LINK = -lai-sdk-cpp-openai -lai-sdk-cpp-core -lz -lbrotlidec -lbrotlienc -lbrotlicommon -lssl -lcrypto

# Append to existing library search paths
PG_LDFLAGS = \
-L/home/nirabhro/Projects/ai-sdk-cpp/build \
-L/home/nirabhro/Projects/ai-sdk-cpp/build/third_party/zlib-cmake/zlib \
-L/home/nirabhro/Projects/ai-sdk-cpp/build/third_party/brotli-cmake/brotli

PG_CONFIG = pg_config
PGXS := $(shell $(PG_CONFIG) --pgxs)
include $(PGXS)