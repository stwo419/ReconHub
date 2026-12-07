# ==================== 基本配置 ====================
TARGET     := server
BUILD_DIR  := build

CXX        := g++
CXXFLAGS   := -std=c++17 -Wall -Wextra -pthread -g -O2
CPPFLAGS   := -I. -I./protobuf -MMD -MP

# 第三方库:先注释,等真正用到再按需打开
# LDLIBS   += -lsqlite3 $(shell pkg-config --libs opencv4 2>/dev/null)
# LDFLAGS  +=

# ---- protobuf ----
PROTO_CFLAGS := $(shell pkg-config --cflags protobuf 2>/dev/null)
PROTO_LIBS   := $(shell pkg-config --libs   protobuf 2>/dev/null || echo -lprotobuf)

CPPFLAGS   += $(PROTO_CFLAGS)
LDLIBS     += -pthread -lsqlite3 $(PROTO_LIBS)

# ==================== 源文件自动发现 ====================
# 递归收集所有 .cpp 和 .cc(含 protobuf 生成的 taskProto.pb.cc),排除 build/
SRCS_CPP := $(shell find . -name '*.cpp' -not -path './$(BUILD_DIR)/*')
SRCS_CC  := $(shell find . -name '*.cc'  -not -path './$(BUILD_DIR)/*')
SRCS     := $(SRCS_CPP) $(SRCS_CC)

OBJS := $(patsubst ./%.cpp,$(BUILD_DIR)/%.o,$(SRCS_CPP)) \
        $(patsubst ./%.cc, $(BUILD_DIR)/%.o,$(SRCS_CC))
DEPS := $(OBJS:.o=.d)

# ==================== 目标 ====================
.PHONY: all clean run rebuild debug

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@ $(LDFLAGS) $(LDLIBS)

# 保留源文件的目录结构到 build/ 下,避免同名 .o 冲突
$(BUILD_DIR)/%.o: ./%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

# ---- 新增:.cc 规则(给 protobuf 生成的 .pb.cc 用)----
$(BUILD_DIR)/%.o: ./%.cc
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

rebuild: clean all

# make debug:带 ASan/UBSan,排查越界、use-after-free 非常有用
debug: CXXFLAGS := -std=c++17 -Wall -Wextra -pthread -g3 -O0 -fsanitize=address,undefined
debug: LDFLAGS  += -fsanitize=address,undefined
debug: rebuild

# 自动依赖:改了 .h 会自动重编依赖它的 .cpp
-include $(DEPS)