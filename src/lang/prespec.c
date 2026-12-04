// 错误处理
// 简单一遍覆盖测试可以验证逻辑完备性要求的检查，使用 assert
//  a) 空指针检查，可以使用 assert，因为即使去掉 assert，空指针也会导致空指针异常直接找到问题
//  b) 除零检查，可以使用 assert，因为去掉也会报异常，直接找到问题所在
//  c) 算法逻辑的验证，使用 assert，因为一旦覆盖性测试通过，可以保证逻辑不会出错
// 其他一切在运行时不能出错的边界条件，一律使用 abort
// 而可以正常出现的错误，要么将错误传递给上层，要么对错误进行处理
// 一个对象可以定制对错误的处理，例如文件在打开是可以指定错误模式
//  . 默认是必须检查文件操作的返回值
//      file = open_file_read("file")
//      if (file == invalid_handle) return // 手动处理错误
//  . 第二种选择是将错误向上层传递
//      file = orerr open_file_read("file") // 错误立即返回，并向主调函数传递文件错误信息
//  . 第三种选择是遇到错误直接中断程序
//      file = abort open_file_read("file") // 错误立即终止程序
// 每个函数都有一个 error 寄存器参数，总是维护一个寄存器参数，保存以下值：
//      arch 32 - r16 thread_self
//                byte alloc_index
//                byte error_index
//      arch 64 - r32 error_code
//                r16 thread_self
//                byte alloc_index
//                byte error_index
//
// 逻辑约束
// 某一类变量的值必须在指定范围
//      force type.field > start_value && < start_value + value_range
//      force type.field with this > start_value && this < end_value
//
// 特殊操作
//      *header file -> num_fonts // 先类型转换，再引用成员
//      let a = [10]int {3, => '0'}
//
// 符号可以分为变量和类型，变量的底层表示其实就是一个内存中地址，包括全局变量、局部变量、
// 函数、跳转标签都是一个地址。类型只是一种语法概念并不占据实际物理世界空间，但这两种符号
// 都可以进行调用，变量的调用其实就是函数，类型的调用相当于模板类型实例化变成具体类型。其
// 实除了变量和类型，还存在一种更概念上的符号称为记号，包括包名、宏名。
//
// branch hint .likely 它优化的是"CPU 取指器走直线有多顺"，而不是"分支预测器猜得有多准"。
// Debug / ReleaseSafe 下完全无效，只在优化的构建模式（ReleaseFast、ReleaseSmall）里参与决
// 策，Debug/ReleaseSafe 里就是个 no-op。使热路径做到零跳转、函数体极小，I-cache 友好。
//
// 接口虚函数表，这种 const 数据放进程序镜像的只读数据区（rodata），和字符串字面量是同类待
// 遇。里面的函数指针是 comptime-known 的，函数地址在链接期就固定了。极端情况可以自己打破
// 惯例：如果你确定某处只有一个实例且极度在意那一次间接寻址，完全可以把字段写成 vtable:
// VTable（按值内嵌）而不是 *const VTable，代价是不再共享、对象变大。std.Io 选了指针方案，
// 是为了对象尺寸最小化和跨对象实例共享；两者都合法，取决于你的取舍。
//
// 关键字，统一各种分支语句和各种循环语句
//  if likely else elif endif final case then for in break fallthrough return 条件语句支持大括号和缩进对齐两种编写方式
//  struct const void embed based of def pub let var undefined defined devel revel
//  continue defer yield range lambda reflex trait cold naked
//  static or this import scoped scope_guard as inf (inferred type 推导的类型)
//  with fad fal todo debug trap local global // 全局变量必须使用 global 引用
//  mod mut imm rua ref gen priv do abstract tane (typename)
//  alignof(type) sizeof(type) offsetof(type.offset) drop
//  where it it.i halt emit print prinf namespace typename
//  where when with overloaded in not_in struct strict
//  or_else or_return or_continue or_break or_final
//  macro using const romem immut local named also
//  async await del from global is lambda nonlocal
//  pass raise try not endif zeroed allowed pragma
//  primt priat prina
//
//  defer_if_error_return deallocate(ptr)
//  file = open_file_read(name) or unreachable
//
// act all are ago alt any auf aut dup rep the // duplicate repeat
// can cat cor con cue des dhu din don dor dyn
// fac far fat fen fer fin fit fou fro fry fur
// gen gre lot off per pat pal phr par
// pre pro rem res rim ron rou rut
// tie via was wow yet as is to of do use
//
// act all are do use ago alt any auf aut can cat cor con cue des dhu din don dor
// fac far fat fen fer fin fit fou fro fry fur gen gre lot off per pat pal phr par
// pre pro rem res rim ron rou rut tie via was wow yet
//
// al bl cl dl el fl gl hl il jl kl ol pl ql rl sl tl ul vl wl xl yl zl
// ac bc cc dc ec fc gc hc ic jc kc oc pc qc rc sc tc uc vc wc xc yc zc
// an ar as at au ax be bi bl by cc df dr dt du
// em en el er es ex fe fn fr gh gl go gr he hi
// id if im in is it io iv ja je ke kr la lf
// ma me ml mr ms mu my na nb nl no nt nu ny
// ob od of oh om on or os ot ou ow ox pa pb pe pf ph pi pl pm po pr ps pu py
// ra re rf ri rl ro rs rv sa se sh sl so to tr tu ul un up ur us ut ve we xi zu
//
// 语句不会返回值，可以通过使用 with 和 where 关键字一前一后让语句变成语句表达式，从而
// 产生一个结果值。
//
// 名称标识符：
//  e_ 预留给错误码字符串，预定义的错误码，只保存错误数值
//  E_ 预留给错误码字符串，动态分配的错误码，保存完整字符串
//  __func() __name__ 以双下划线开始的名称都是保留关键字
//  标识符可以使用数字开头，此时不能以数字结尾，如果不以数字开头则可以使用数字结尾
//  单下划线有特殊含义，不能作为一般标识符使用，使用单下划线结束的结构体成员是私有成员
//  可以使用 #{name} 定义任意的标识符，例如 #{if} #{int}
//  3rd2.0 3rd2.2p 以数字开头的标识符，访问元组成员可能与浮点冲突
//
// 命名空间：
//  1.  函数和闭包内部，会定义一个完全隔离的独立的局部作用域空间，在进入函数和闭包后，
//      除了捕获参数和函数实参名称外，不定义任何其他局部名称。对于全局名称，函数和闭包
//      只能访问当前文件中引入的全局名称。
//  2.  当前文件作用域，相当于一个除去函数定义的文件作用域函数。
//  3.  闭包和宏定义的内部变量也具有局部性，所有外部引入的参数都需要明确声明。
//  4.  函数内部定义的变量名，可以覆盖全局名称，但不能覆盖局部作用域中的名称，平行作用域可以出现相同变量名吗
//  5.  因此函数局部作用域中的变量名，可以与全局类型名或全局变量名同名，同名的类型名和
//      变量名，优先识别为变量，但其后不是操作符（包括分隔符）则识别为类型名。如果覆盖
//      的全局类型与变量的类型是同一个类型，仍然可以通过 typeof(name) 访问到全局类型。
//      如果覆盖的全局类型与变量的类型不是同一个类型，仍然可以通过 global.name 访问到
//      全局的类型名称。如果局部变量覆盖的是全局变量，也仍然可以通过 global.name 访问
//      这个全局变量。当前文件作用域中的不冲突的名称，也仍然可以通过 name 直接访问。而
//      全局作用域中引入的与当前文件全局作用域完全隔离的名称，一定不会与当前函数局部作
//      用域内的名称冲突，也仍然可以通过 #std.io.print 访问。
//  6.  函数内部定义的类型名，也可以覆盖全局名称，但不可以覆盖局部作用域中的变量名，也
//      不可以覆盖局部作用域中定义的类型名，以及其他局部名称。但是使用该类型可以定义一
//      个同名的变量名，该类型可以通过 !name 访问到。
//  7.  offset!(std.date).year 使用操作符 ! 专门用于涉及类型的操作，例如 offset!date.year 表示
//      类型 date 字段 year 的字段偏移值，sizeof!date.year 字段的大小，另外类型的
//      的大小可以通过 sizeof!date 表示，alignof!date 表示对齐字节，而字段的对齐字节
//      可以通过 alignof!year!date 表示。!array(int, 4)，typeof(get_array_genric_type())(int, 4)
//  8.  如果成员变量名称与成员函数名称冲突，成员变量名称可以使用 a.__field__.name 访问
//  9.  如果变量名与类型名冲突 a = !point cond true ? {10, 20} : {30, 40}
//
//      array(int, 4)
//      std::file.offset
//      date.field.#type
//      date.field.#tyid
//      date.field.#size
//      date.field.#self
//      date.field.#name
//      date.field.#align
//      date.field.#offset
//      date.#type
//      date.#tyid INTEGER FLOAT STRING ARRAY STRUCT PROCEDURE POINTER TYPE
//      date.#name name offset runtime_size enum_type_flags & .STRICT
//      date.#self
//      date.#size
//
//      !array(int, 4)          type!array(int, 4)
//      offset!(std.file)       offset!type.field
//      typeof!date.field       typeof!type.field
//      typeid!date.field       typeid!type.field
//      sizeof!date.field       sizeof!type.field
//      nameof!date.field       alignof!type.field
//      alignof!date.field
//      offset!date.field
//
//      每个文件都有一个默认的文件作用域，当导入到其他文件时，其中的符号还是在其文件作
//      用域中，需要通过导入时的文件名作为名字空间访问，或强制导入全部公开符号。结构体
//      仅能够在自己所在文件修改，一旦离开自己的文件，结构体字段都变成只读字段，要修改
//      字段值必须到结构体所在的文件添加修改代码。
//
//      import "path/array.code" // 名字空间为 array
//      import string "path/string-view.code" // 文件名不是合法标识符时必须显式提供名字空间名称
//      import * "path/string-view.code" // 或者强制导入所有公开符号
//
//      import <array> // 标准库位于 std 名字空间中
//      import "array" // 一个代码文件最多提供一个名字空间，或者不定义名字空间
//      import 3rd "array" // 当代码文件没有定义名字空间时，导入时可以提供一个
//      import std.* 3rd.* // 导入名字空间中的名字到当前文件中，这些导入的名字仅当前文件可见
//      use namespace std
//      use std_array std::array
//      use int_type int
//      let pi 3.1415926
//
//  使用 <file> 导入的代码，都是位于 std 名字空间中，标准头文件打包成了一个特殊格式，不能直接将文件加入到其中，编译器会检查标准库文件名称。
//  <assert> <complex> <math> <tgmath> <stdarg> <stddef> <stdlib> <stdio> <time>
//  <thread> <array> <string> <list> <vector> <memory> <atomic> <flat_map>
//
//  一个代码模块可以是一个文件，或者是一个包含 module.code 的文件夹。例如系统模块目录
//  下的文件 random.code 可以通过 import "random" 导入，或者一个名为 basic 的目录包
//  含模块文件 module.code 可以通过 import "basic" 导入。module.code文件通常用于汇
//  集文件夹中的所有源文件，使用#load来完成此操作，#load 相当于 C 语言的 #include 命
//  令。
//          #load "Array.code";
//          #load "Simple_String.code";
//          #load "String_Builder.code";
//          #load "Print.code";
//          #load "Int128.code";
//          #load "Apollo_Time.code";
//          #load "string_to_float.code";
//          #load "float_to_string.code";
//
//  #load 相当于将所属程序的代码都集中到一个文件中，例如 main 源文件就是将所有相关的代
//  码都集中到一起形成最终的程序。想知道#load和#import之间的区别吗？#load 的代码可以访
//  问全局作用域，但 #import 的代码没有，#import 可以引入命名导入。
//
//          import math "tgmath"
//          y = math::sqrt(2.0)
//          using namespace math
//          y = sqrt(2.0)
//
//          import "math_a"
//          import "math_b"
//          y = sqrt(2.0) // 名字冲突
//
//          import math "math_a"
//          import "math_b"
//          y = sqrt(2.0) // 来源于 math_b
//          y = math::sqrt(2.0) // 来源于 math_a
//
//          import math "math_a"
//          import libm "math_b"
//          y = math::sqrt(2.0)
//          y = libm::sqrt(2.0)
//
//          import "path/single_file.code"
//          import "path/folder/*.code" // 为了安全不能导入所有，只能一个一个文件导入
//          import "path/folder" // 导入 path/folder/module.code
//
// 代码导入功能，仅简化 C 语言的头文件搜索规则：
//  1.  为每个搜索路径定义一个确定的库名称，一个路径与一个库名称唯一对应
//  2.  导入文件时，必须基于指定的库名为基准引入文件，有两个特殊的库名 std 和 sys
//  3.  从初始导入点开始，导入路径自动展示出当前代码构建的全貌，无需编写额外的文件构建
//      依赖关系，就可以自动完成编译，也就是构建项目的所有文件依赖都自动包含在源代码中
//  4.  如果文件提供了一个代码分块，使用代码的分块名称，如果代码没有分块就直接导入全局空间
//  5.  不同的库名下，可以定相同的包名，除了当前项目，导入的代码都必须以库名加包名的方式访问
//  6.  不支持名字空间，但支持导入时添加名字前缀和定义别名，手动函数名重载，类型内部常量和类型
//  7.  单个文件不能定义名称前缀，导入添加的名字前缀不能声明为公开可见，添加一个前缀后，当前文件不能再使用该前缀定义新的名称
//  8.  还可以批量重命名去掉前缀，但是可能需要做一些额外的限制，比如 log 与数学函数重名，去掉前缀的名字会与标准库名字重名
//  9.  能够去掉前缀的前提，被导入的名字在定义时需要加上 may strip 限定，并在文件中定义前缀名称 def ^prefix_
//  0.  或者直接定义可选的名字 def prh_array_push|array_push([3]int self, int elem) { ... } // 默认使用长名字，当手动剥去前缀时可以使用短名字
//          import <array.rua> // std "array.rua" 的省略写法，也只能使用这种省略写法
//          import "array.rua" // 从当前目录导入文件
//          import "utils/test.rua" // 从当前目录导入文件
//          import "../helpers.rua" // 以当前目录为基准导入文件
//          import std "array.rua" // 导入标准库中 array.rua 文件中的所有包（但会按实际访问情况进行编译），可以一个或多个包名，或者没有定义任何包名，所有定义导入到 std 名字空间下
//          import bar:foo "libfoo.rua" // 如果文件中包含名为 foo 包名，因为这些名称要导入到 bar 名字空闲下，这里表示将 bar::foo:: 重命名为 bar::
//          import rgl:rgl "path/librgl.rua" // 将 rgl::rgl:: 重命名为 rgl::
//          import vendor "path/libfab.rua" // vendor::fab::
//          import vendor "path/librgl.rua" // vendor::rgl::
//          using namespace vendor::rgl
//          using fab vendor::fab
//          using std_<name> std::name
//          let a = std::array {1, 2, 3}
//          let a = std_array {1, 2, 3}
//
//  1.  由于可以添加前缀名字空间，因此代码无需定义名字空间
//
//          [array]
//
//          struct (anytype T, reg SIZE)
//          {
//              [SIZE]T data
//              reg size
//          }
//
//          lambda (array(T, SIZE) self) int capacity ::
//          {
//              return self.SIZE
//          }
//
//          size(array(T, SIZE) self)
//          {
//              return self.size
//          }
//
//          push(array(T, SIZE) self, T data)
//          {
//              assert(self.len < self.SIZE)
//              self.data[self.len] = data
//              self.len += 1
//          }
//
//          -- stack --
//
//          def stack $(anytype T, reg SIZE) {
//              [SIZE]T data
//              reg top
//          }
//
//          def push(stack($T, #SIZE) self, T data) {
//              self[self.top] = data
//              self.top += 1
//          }
//
//          def pop(stack($T, #SIZE) self, &T) {
//              assert(self.top > 0)
//              self.top -= 1
//              return self.data[self.top]
//          }
//
//          -- test --
//
//          def __init__(void) {
//          }
//
//          def __exit__(void) {
//          }
//
//          /std.io/
//
//          def writer
//          {
//              reg capacity
//              reg offset
//              *byte buffer
//          }
//
//          def reader
//          {
//              reg offset
//              *byte buffer
//              reg length
//          }
//
//          [writer]
//
//          struct
//          {
//              reg capacity
//              reg offset
//              *byte buffer
//          }
//
//          interface
//          {
//              (*writer self, []byte data, return reg) write
//              (*writer self, *iodata data, *iovec pend, return reg) writev
//              (*writer self, *file_reader file + face, reg bytes, return reg) drain
//              (*writer self, reg preserve, reg bytes, return bool) rebase
//          }
//
//          from([]buffer, return writer + memory_write_face)
//          {
//              return {.capacity = buffer.size, .offset = 0, .buffer = buffer}
//          }
//
//          dynamic(reg initial_capacity, return writer + dynamic_write_face)
//          {
//              let buffer = buffer_malloc(initial_capacity)
//              return from({buffer, buffer.size})
//          }
//
//          ---
//
//          writer
//
//          -- writer -- // 定义以 writer 为第一个参数的函数，只有此范围内的函数能以 w.func() 的形式调用，该名字空间只能存在唯一一个
//
//          // let w = std.io.writer.from(buffer)
//          // w.write(data) // 相当于 std.io.writer.write(w, data)
//
//          def from([]buffer, &writer)
//          {
//              return {.capacity = buffer.size, .offset = 0, .buffer = buffer}
//          }
//          .write(*writer self, []byte data, &reg)
//          {
//          }
//          .writev
//          {
//          }
//          .drain
//          {
//          }
//
//          def 
//          .write(*writer self, []byte data, &reg)
//          {
//          }
//          .writev
//          {
//          }
//          .drain
//          {
//          }
//          ."need deinit"(*writer self)
//          {
//              buffer_delete(self->buffer)
//          }
//
//          def write(*writer self + face, []byte data)
//          {
//              assert(self.offset <= self.capacity)
//              if (data.size <= self.capacity - self.offset)
//              {
//                  memcopy(self.buffer + self.offset, data, data.size)
//                  self.offset += data.size
//                  return data.size
//              }
//              return self.face.write(self, data)
//          }
//
//          -- reader --
//
//          ---
//
//          def fd_handle {
//              rax [1] nonblock [signed:] handle
//          }
//
//          def fd_writer {
//              fd_handle handle
//              writer embed
//          }
//
//          def fd_reader {
//              fd_handle handle
//              reg capacity
//              reader embed
//          }
//
//          def file_writer {
//              fd_writer embed
//          }
//
//          def file_reader {
//              i64 filesize
//              fd_reader embed
//              r32 read_error
//          }
//
//          def rand_writer {
//              writer embed
//              reg length
//          }
//
//          def rand_writer extend writer interface {
//              writer.interface embed
//              (*writer self, byte file_offset_0_file_end_1, &i64) offset
//              (*rand_writer self, i64 offset) seek_by_write
//          }
//
//          def rand_reader {
//              reader embed
//          }
//
//          def rand_reader extend reader interface {
//              reader.interface embed
//              (*reader self, byte file_offset_0_file_end_1, &i64) offset
//              (*rand_reader self, i64 offset) seek_by_read
//          }
//
//          def rand_stream {
//              rand_writer embed
//              rand_reader embed.rand_writer.offset
//          }
//
//          -- rand --
//
//          def seek_by_write(*rand_writer self + face, i64 offset)
//          {
//              self.length
//          }
//
//          def reader_from([]byte data, &rand_reader)
//          {
//
//          }
//
//          def writer_from([]byte data, &rand_writer)
//          {
//              return {.capacity = data.size, .buffer = data}
//          }
//
//          def writer_dynamic(reg initial_capacity, &rand_writer)
//          {
//              let buffer = buffer_malloc(initial_capacity)
//              return writer_from({buffer, buffer.size})
//          }
//          ."need deinit"(*rand_writer self)
//          {
//              buffer_delete(self.buffer)
//          }
//
//          def stream_from([]byte data, &rand_stream)
//          {
//
//          }
//
//          def stream_dynamic(reg initial_capacity, &rand_stream)
//          {
//
//          }
//
//          def file_reader {
//              i64 position
//              std.io.file_reader embed
//              rand_reader embed.offset
//          }
//
//          def file_writer {
//              i64 position
//              i64 filesize
//              std.io.file_writer embed
//              rand_writer embed.capacity
//          }
//
//          def file_stream {
//              file_writer embed
//              file_reader embed.position
//          }
//
//          ---
//
//          import <lang.code> // 导入标准头文件
//          import "lang.code" // 相对于当前目录
//          import "../lang.code" // 相对于当前目录
//          import {path} "lang.code" // 相对于 path 目录
//          import {path} "../lang.code" // 相对于 path 目录
//          import {path} "lang/math.code" // 相对于 path 目录
//          import lib {path} "lang/math.code" // 添加 lib 名字空间前缀
//          import lib "lang.code" // 如果冲突可添加一个名称前缀
//          import 3rd "math.code"
//
//          def writer lib.std.io.writer
//          def sin 3rd.math.sin
//          def math.* 3rd.math.*
//
//          fn main(int argc, [][]byte argv, &int)
//          {
//              return 0
//          }
//
//          // 名字空间名称和类型名称必须提前声明，函数名称和标签名称不需要提前声明，变量名称必须先定义后使用
//
//          import   "mylib.code" // 从当前目录导入 mylib.alpha.array.push
//          import m "mylib.code" // m.array.push m.stack.push
//          import * "mylib.code" // array.push array(int, 32) a 这里 array 表示 array 空间下同名的符号即数组
//          import   "mylib.code" array // mylib.alpha.array.push
//          import m "mylib.code" array // m.array.push
//          import * "mylib.code" array // array.push
//          import   "mylib.code" array as mylib_array // mylib_array.push
//          import m "mylib.code" array as mylib_array // mylib_array.push
//          import * "mylib.code" array as mylib_array // mylib_array.push
//          import * "mylib.code" array * // push
//          import   "mylib.code" { array stack } // mylib.alpha.array.push mylib.alpha.stack.push
//          import m "mylib.code" { array stack } // m.array.push m.stack.push
//          import * "mylib.code" { array stack } // array.push stack.push
//          import   "mylib.code" { array as a stack as s } // a.push s.push
//          import m "mylib.code" { array * stack as s } // push s.push
//          import * "mylib.code" { array * stack * } // 如果出现名称冲突则非法
//          import * "mylib.code" {*} // 如果出现名称冲突则非法
//
//          import   "|dir|mylib.code" // 从指定目录导入 mylib.alpha.array.push
//          import m "|dir|mylib.code" // m.array.push m.stack.push
//          import * "|dir|mylib.code" // array.push array(int, 32) a 这里 array 表示 array 空间下同名的符号即数组
//          import   "|dir|mylib.code" array // mylib.alpha.array.push
//          import m "|dir|mylib.code" array // m.array.push
//          import * "|dir|mylib.code" array // array.push
//          import   "|dir|mylib.code" array as mylib_array // mylib_array.push
//          import m "|dir|mylib.code" array as mylib_array // mylib_array.push
//          import * "|dir|mylib.code" array as mylib_array // mylib_array.push
//          import * "|dir|mylib.code" array * // push
//          import   "|dir|mylib.code" { array stack } // mylib.alpha.array.push mylib.alpha.stack.push
//          import m "|dir|mylib.code" { array stack } // m.array.push m.stack.push
//          import * "|dir|mylib.code" { array stack } // array.push stack.push
//          import   "|dir|mylib.code" { array as a stack as s } // a.push s.push
//          import m "|dir|mylib.code" { array * stack as s } // push s.push
//          import * "|dir|mylib.code" { array * stack * } // 如果出现名称冲突则非法
//          import * "|dir|mylib.code" {*} // 如果出现名称冲突则非法
//
//          import dir "mylib.code" // 同一目录下不能有相同的 /mylib/alpha/ 等
//          import dir "mylib.code" /mylib/alpha/ /mylib/blpha/ b /mylib/clpha/ * /mylib/dlpha/ *.* /mylib/elpha/ // * 只能在 * 的基础上
//          import dir "mylib.code" /mylib/alpha/ {alpha, blpha} /mylib/blpha/ b {clpha c, dlpha d} /mylib/clpha/ * {elpha *, flpha f, ...}
//          import dir "mylib.code" *
//          import dir "mylib.code" *.*
//
//          using mylib_array_push mylib_array.push
//          using mylib_array_* mylib_array.*
//
// 一个工程可以包含多个库（library），每个库可以包含多个命名空间或代码包，例如：
//  1.  标准库 std 可以包含各种代码包 std.array std.string
//  2.  只分为两个级别，库和包，不会出现 std.array.index
//  3.  import "std.array" 的时候，实际是导入一个代码包 array，其中的符号必须通过 array::push 进行访问
//  4.  库集合，例如 std，是通过命令行参数或配置文件，如果没有提供使用默认库路径的配置文件，便在编译时传入编译器
//          import "std.array/index" // 在库 std 所定义的目录中查找名为 array 的子目录，标准库可以省略库名称前缀，并使用 <> 形式导入
//          import "vendor.raylib"
//  5.  如果不指定库名称前缀，在代码文件所在的当前文件开始查找
//          import "utils" // 相对于当前文件所在目录查找名为 utils 的子目录
//          import "utils/test" // 相对于当前文件所在目录查找名为 utils 的子目录，以及 utils 下的子目录
//          import "../helpers" // 在上一级目录中查找名为 helpers 的子目录
//  6.  或者将库名称定义为指定一个库描述文件，这样代码包的引入就不需要放到引号内
//          import std.array // 使用库名称引入代码包
//          import "../utils/test" // 根据当前目录引入代码包
//
// 库名称可以定义为一个目录，该目录下的 build.code 描述该库所有的代码文件，以及各自所属包名。
// 库名称也可以定义为一个具体的文件，该文件就是该库的所有代码，整个库的所有代码到发布在单个
// 文中，文件头部声明了该库所有的代码包层次。
//
// 可以发布二进制库，但这个库必须直接编辑（通过集成开发环境）并直接生成，不能有任何副本，
// 库的描述信息放在私有的第二个文件中，如果要闭源该私有文件不公开发布。
//
//  bin/data/ 数据文件，比如字体、图像、声音、视频、文本
//  bin/program.exe
//  lib/core.lib
//  src/main.rua 代码文件
//  src/file.rua 代码文件
//  src/base/code.rua 模块文件
//  drive.ras
//  hello.rua
//  rua_out/target/ruas
//  rua_out/target/data
//  rua_out/target/libs
//  rua_out/target/hello
//
//  文件中使用 def 定义的符号属于文件作用域（局部于文件），使用 pub 定义的符号数据全局
//  作用域（属于全局，可被其他文件导入后访问），在函数中定义的局部变量和常量属于局部作用
//  域（仅在当前代码块中可见）。另外再定义模块作用域？每个模块都有自己完全封闭的作用域，
//  它看不到全局作用域，也看不到其他模块。为了避免在引入一些代码之后，导致后面引入的模块
//  代码出错，需要隔离？或许需要考虑定义一些规则避免这种情况？
//
//  Jai 中的所有类型都具有类型 Type，Type 的类型也是 Type。代码也是一种类型。如果类型
//  是常量（换句话说，在编译时已知），您可以用该类型声明其他变量。编译器在编译时对所有类
//  型有完整的了解，其中一些在运行时仍然可访问（所谓的运行时类型信息，或 RTTI）。Any 类
//  型（在模块 Preload 中定义）是最宽泛的类型。它包含并匹配所有其他类型。所有类型的值都
//  可以转换为 Any。这允许您使用一个变量来赋值不同类型的值，例如大于任意类型的值。Any
//  类型的大小为 16 字节。它实际上是 C 语言中 void 指针的更具信息性且类型安全的版本，
//  包含一个指向类型的类型指针和一个指向值的 void 指针。它在处理指向不同类型的异构指针
//  数组时非常有用。某些语言（如 Java）有引用而不是指针。引用用于用另一个名称引用现有变
//  量，而指针用于存储变量的地址。Jai 没有引用，只有值和指针。
//
//      def Any_Struct {
//          *Type_Info type // 8 字节
//          *void value_pointer // 8 字节
//      }
//
//  内层匿名函数不能访问外层函数的变量，但可以引用外层作用域定义的常量、命令，因为函数也
//  是常量，也可以调用。
//
//  The philosophy here is that the compiler itself should simply be fast enough
//  that incremental builds are unnecessary. 编译器足够强大，编译快到以至于增量编译
//  都不再需要。
//
// 函数的实现：（函数的跨函数代码跳转执行避免重复代码？？？）
//  1.  函数参数可以设置对齐限制，编译器会强制检查类型的对齐属性是否满足要求
//  2.  函数本身也可以设置对齐属性，编译器会将函数生成对对应对齐的地址处
//  3.  不使用成员函数调用语法，所有函数调用都使用 C 函数调用方法
//  4.  a.field 语法仅表示变量 a 访问其类型的内部成员，或类型 a 访问类型的内部成员
//  5.  支持函数重载，支持可选参数和命名参数，可以通过命名参数不按声明顺序传递参数
//  6.  指针可修改和不可修改性复杂度很大，正确实现的难度很大，只要传指针就认为会修改
//  7.  函数参数的传值和传指针与 C 函数相同，而调用约定可能不同，但仍然兼容 C 调用约定
//  8.  当传值时，表示不修改传入的参数对应的变量，如果传入大于指针大小的类型例如 vec3，
//      如果函数内部确实不会修改参数的内容，可以直接传传入变量的地址，否则需要进行拷贝。
//      默认对于大小不大于指针的参数，其副本是可以修改的，声明为 mut 没有任何效果。对
//      于大小大于指针的参数，其副本默认是不可修改的，如果要修改参数副本，需要声明 mut
//      从而传递实参的一份拷贝，实现对副本的修改不会影响传入的实参。
//
//      只有小于等于两个字长的命名类型才可以传值，其他都只能传地址，传地址的变量如果不想
//      修改其自身，可以使用语法 test(&copyof a)，即使是双字长的结构体也只传一个指针，
//      因为需要修改成员，传递一个成员指针和两个成员指针区别不大。在函数中对传入的参数
//      取地址，可能（通过寄存器而不是通过栈传递的情况下）需要将寄存器中的值重新复制到
//      栈中。
//
//      别再告诉我成员函数很好，因为你可以输入 obj. 然后在 IDE 中输入点后获得过程列表。
//      你显然也可以用扁平函数做到这一点。请别再告诉我这个了，谢谢。例如数组字符串操作
//      可以以 array_push string_push 等名称，而操作概念化编译器可以移除前缀来识别，
//      或者显式定义概念。
//  9.  每个函数都有一个隐藏的当前环境的指针参数
//  10. 允许以 name.getter 形式用字段的方式调用函数
//
// 函数的名称，以及是否重载。为了编译器的简单性，仅支持显式重载，并且在对应的命名空间
// 中，即使是显式的重载名称，都不能有名字的重叠。另外，也支持操作符的重载，例如 __equal__
// __less__ __add__ __sub__ __mul__ __div__ __mod__ 等显式的重载名称，这些名称都必须是
// 显式的重载名称。
//
// 显式函数重载，为了显式性和简洁性，隐式过程重载会使作用域系统复杂化。在 C++ 中，你不
// 能在过程内部嵌套过程，因此所有过程查找都在全局作用域进行。在 Odin 中，过程可以嵌套
// 在过程内部，因此，在隐式重载的情况下，确定应该使用哪个过程是复杂的。显式重载有许多
// 优点：
//  1.  明确什么被重载了
//  2.  如果需要，能够引用特定的过程
//  3.  清楚实体名称属于哪个作用域
//  4.  如果需要，能够特化参数多态过程，这些过程具有相同的参数但有不同的约束（参见 where 子句）
//
//      def to_string(overloaded) {
//          int_to_string
//          float_to_string
//      }
//
//      def int_to_string(int a, &string) { ... }
//      def float_to_string(float a, &string) { ... }
//
//      allowed overload push { // 重载的名称 push 会覆盖前面所有的 push 函数名称和重载名称，一个文件只能一个不重名的重载名称
//          array_push(*array self)
//          string_push(*string self)
//      }
//
// 过程或记录的多态参数的约束可以通过在打开 { 之前立即使用 where 子句来表达，而不是在类型
// 或常量的首次提及处。此外，where 子句可以将约束应用于任意类型，而不仅仅是多态类型参数。
// where 子句可能有用的一些情况如下：
//
//  1.  参数的正确性检查，可以分为静态检查 static 和动态检查 where
//      def simple_sanity_check([2]int x) where len(x) > 1 && typeof(x) == [2]int {
//          prinf(x)
//      }
//  2.  过程的参数多态性检查
//      def cross_2d($T/[2]$E a b, &E) where E::type_is_numeric { // [4]E a 成员名称 xyzw rgba 可以粘连 xy xx rrga
//          return a.x*b.y - a.y*b.x
//      }
//      a mov [2]int {1, 2}
//      b mov [2]int {5, -3}
//      fmt.prinf(cross_2d(a, b))
//      def cross_3d($T/[3]$E a b, &T) where E::type_is_numeric {
//          let PI 3.1415926
//          use type {int a b}
//          use int_ptr *int
//          x mov a.y*b.z - a.z*b.y
//          y mov a.z*b.x - a.x*b.z
//          z mov a.x*b.y - a.y*b.x
//          return T{x, y, z}
//      }
//      x mov [3]f32{1, 4, 9}
//      y mov [3]f32{-5, 0, 3}
//      fmt.prinf(cross_3d(x, y))
//      // 失败情况
//      // i mov [2]bool{true, false}
//      // j mov [2]bool{false, true}
//      // fmt.prinf(cross_2d(i, j))
//  3.  解决过程分组中多态过程的歧义
//      def foo([$N]int x, &bool) where N > 2 {
//          prinf(#procedure, "was called with the parameter", x)
//          return true
//      }
//      def bar([$N]int x, &bool) where N > 0 && N <= 2 {
//          prinf(#procedure, "was called with the parameter", x)
//          return false
//      }
//      def baz(overloaded) {
//          foo bar
//      }
//      x mov [3]int{1, 2, 3}
//      y mov [2]int{4, 9}
//      ok_x mov baz(x)
//      ok_y mov baz(y)
//      assert(ok_x == true)
//      assert(ok_y == false)
//  4.  记录类型的参数多态参数限制
//      def Foo $(anytype T, int N) where T::type_is_integer && N > 2 {
//          [N]T x
//          [N-2]T y
//      }
//      use T i32
//      let N 5
//      f mov Foo!(T, N)
//      #assert(size_of(f) == (N+N-2)*size_of(T))
//
//  有关传参
//
//      指向的内容不可修改，使用 & 传递指针 &point，指向的内容当前默认只会被当前函数
//      修改（即只由当前线程修改），如果是可并行修改的内容，该变量或指针需要声明为 ^，
//      避免被编译器优化。
//          def func(&point)
//          def func(*point)
//          def func(^point)
//          def func(&^point) // 当前函数不修改，但是可能被其他线程修改
//          def func(*^point) // 当前函数会修改，其他线程也可能修改
//
//      1.  传值表示不修改，传指针表示仅本函数修改，传^指针表示随时可能被异步修改
//      2.  结构体不存在间接指针，结构体定义即是结构体实际内容，以使上面的传参模式即简单又满足需求
//      3.  传值时表示不修改，除了特殊的传递不大于两个指针的结构体都传地址，这种参数可以取地址
//      4.  对于指针参数，本身不可修改，如果要修改指针，必须传指针的指针
//      5.  传值的参数不可修改，但可以复制覆盖为新的同名变量 (int a) { let a = a a = 1 }
//      6.  传值不可修改，被标记的且不大于两个指针的传值，大于的传地址可以取地址但不可修改，因此指针和基础类型的值参数都不能取地址
//      7.  传指针 *type 可以修改指向的类型的值，但不可以修改指针本身，也不能取指针的地址
//      8.  传指针 **type 可以修改指针 *type 以及类型值的内容，但不可以修改 **type 的值
//      9.  还有一种情况是，传指针但不修改指向的内容 *type，可用于基础类型和不大于两个指针的类型传地址但又不可修改
//      0.  传值表示不修改不可取址，修改或者需要地址就传指针
//
//          基础类型 (int a) 不可修改不可取地址，(*int a) 可修改有地址，(*imm int a) (&int a) 不可修改有地址
//          指针类型 (*int a) 指针不可修改不可取地址，(**int a) 指针可修改有地址，(&*int a) 不可修改有地址
//          小型类型 (slice s) 不可修改不可取地址，(*slice s) 可修改有地址，(&slice s) 不可修改有地址
//          大型类型 (type a) 不可修改可取地址 *imm type，(*type a) 可修改有地址
//          大型传值 (type a) 相当于传不可修改指针 (*imm type a) 或 (&type a)，无特殊标记的结构体类型传值都传地址
//
//          calc(byte a) // 不修改 a
//          calc(*byte a) // 修改 a，是指针不是数组，不能使用数组下标访问
//          calc(@byte a, reg n) // 数组，但是数组大小需要额外的参数指定
//          calc(*@byte a, reg n) // 数组，可修改
//          calc([]byte a) // 数组切片 a.data a.size a[0]
//          calc(*[]byte a) // 数组切片，可修改
//          calc([8]byte a) // 常量大小的固定数组 a[0] a[1]
//          calc([?]byte a) // 运行时固定数组，但是大小在类型外部 struct { int size [size]byte data } 这里的 data 可以传给 [?]byte 参数
//          calc([#]byte a) // 运行时大小不变的固定数组 [reg size] byte byte ...
//          calc([&]byte a) // 容量固定大小可变的数组 [reg fixed_capacity reg size] byte byte ...
//          calc([@]byte a) // 动态数组，容量可变的数组
//
//          calc(string s) // 动态字符串，没有字符串类型，只有对应的 []byte [#]byte [&]byte [@]byte 类型
//
//          calc(->int a) 单链表
//          calc(<>int a) 双链表
//          calc(>=int a) 三链表
//          calc(>>int a) 队列
//          calc(|>int a) 栈 a.top a.pop a.push(1)
//          calc([:]int) // 集合 {1, 2, 3}
//          calc([string:]int a) // 映射 {"a":1, "b":2} a."a" a["a"] a[s]
//          calc(|flat_map|[string:]int a)
//
//  有关所有权
//
//      def array $(any T) {
//          *!T data    // *! 表示该结构体拥有内存的所有权
//          reg size
//          reg capacity
//      }
//
//  有关测试
//
//      将代码的即时测试兼容特殊注释中，例如：
//      // inline test fn_pointer_type
//      // type A = fn();
//      // type B = unsafe fn();
//      // type C = unsafe extern "C" fn();
//
//  关于指针
//
//      严格别名优化（Strict-Aliasing Optimization）是 C/C++ 编译器的一种优化策略，基于
//      C/C++ 标准中的严格别名规则（Strict Aliasing Rule）。C/C++ 标准规定：不同类型的指
//      针不能指向同一块内存。即，通过 int* 和 float* 访问同一个地址是未定义行为（Undefined
//      Behavior, UB）。编译器据此假设：不同类型的指针永远不会重叠，从而进行激进优化。
//
// Rust's macro system is significantly more structured than C's, using
// token-stream manipulation rather than raw text substitution. Rust macros can
// be powerful, but procedural macros in particular are widely considered
// complex and difficult to write correctly.
//
// In Jai, metaprogramming is designed to feel like ordinary programming. Code
// can be represented and manipulated as strings, then inserted at compile time
// with #insert. Functions can be generated through string manipulation
// routines. Macros are syntactically indistinguishable from regular function
// calls. The intention is that metaprogramming in Jai should not feel like a
// separate, intimidating system — it should feel like writing normal code that
// happens to run at compile time.
//
// One area where Rust's macro system goes further is arbitrary syntax:
// procedural macros can process token streams flexibly enough that developers
// have embedded small domain-specific languages inside Rust. Jai's out-of-order
// compilation model makes this kind of arbitrary syntax extension incompatible
// with its design, so Jai does not support it.
//
// Rust and Jai both support hygienic Lisp-like macros that execute at compile
// time, , enabling metaprogramming.
//
// LIST 的宏实现：
//
// 宏的实现：
//  1.  本质上说，宏是一种编写可以生成源代码的代码的方式，称为元编程。宏具有一些函数所
//      没有的额外能力，函数必须声明函数具有的参数数量和类型，宏则可以接受可变数量的参
//      数。宏在编译器解释代码含义之前就被扩展，因此宏可以例如在给定类型上实现 trait。
//      函数不能这样做，因为它在运行时被调用，而 trait 需要在编译时实现。实现宏而不是
//      函数的缺点是，宏定义比函数定义更复杂，因为你正在编写编写源代码的源代码。由于这
//      种间接性，宏定义通常比函数定义更难阅读、理解和维护。宏和函数之间的另一个重要区
//      别是，你必须在文件中调用宏之前定义宏或将它们引入作用域，而函数你可以在任何地方
//      定义并在任何地方调用。
//  2.  Rust 中最广泛使用的宏形式是声明宏，或简称为"宏"，在其核心，声明宏允许你编写类
//      似于 Rust match 表达式的内容。值是传递给宏的字面 Rust 源代码，模式与该源代码
//      的结构进行比较，当匹配时，与每个模式关联的代码替换传递给宏的代码。这全部发生在
//      编译期间。
//  3.  我们可以使用 vec! 宏创建两个整数的向量或五个字符串切片的向量。我们无法使用函数
//      来做同样的事情，因为我们无法预先知道值的数量或类型。
//          #[macro_export]
//          macro_rules! vec {
//              ($($x:expr), *) => {
//                  {
//                      let mut temp_vec = Vec::new();
//                      $(
//                          temp_vec.push($x);
//                      )*
//                      temp_vec
//                  }
//              };
//          }
//  4.  这里我们有一个带有模式 ( $( $x:expr ),* ) 的目标，宏定义中的有效模式语法与普
//      通模式语法不同，因为宏模式是针对 Rust 代码结构而不是值进行匹配的。首先，我们使
//      用一组括号来包含整个模式。使用 $ 在宏系统中声明一个变量，该变量将包含与模式匹配
//      的 Rust 代码。接下来是一组括号，捕获与括号内模式匹配的值，用于替换代码。在 $()
//      内是 $x:expr，它匹配任何 Rust 表达式，并将表达式命名为 $x。$() 后面的逗号表示，
//      与 $() 中代码匹配的代码的每个实例之间必须出现字面逗号分隔符，* 指定该模式匹配零
//      个或多个前面的任何内容。
//  5.  当我们用 vec![1, 2, 3]; 调用此宏时，$x 模式与三个表达式 1、2 和 3 匹配三次。
//      现在让我们看看与此目标关联的代码主体中的模式：$()* 内的 temp_vec.push() 根据
//      模式匹配的次数生成零次或多次，每次匹配 $() 的一部分，$x 被替换为每个匹配的表达
//      式。
//  6.  宏的第二种形式是过程宏，它更像函数（并且是一种过程）。过程宏接受一些代码作为输
//      入，对这些代码进行操作，并产生一些代码作为输出，而不是像声明宏那样匹配模式并用
//      其他代码替换代码。定义过程宏的函数接受 TokenStream 作为输入，并产生 TokenStream
//      作为输出。
//
//  https://doc.rust-lang.org/reference/macros-by-example.html
//  https://lukaswirth.dev/tlborm/ (https://zjp-cn.github.io/tlborm/)
//
//  static if defined(x) && y > 3 {
//      def a int
//  } else if expr {
//
//  } else {
//
//  }
//
//  static if defined(x) && y > 3 { def var int a }
//
//  static if defined(x) && y > 3 {
//      def a int
//  }
//
//  def add(@x) #macro
//  ''' @x + 2 + x // 第二个 x 是当前环境中的一个名称
//
// https://github.com/Jai-Community/Jai-Community-Library/wiki/Getting-Started#macros
//
// 实现卫生宏（hygienic macros），卫生宏不会导致任何意外的标识符捕获，卫生宏仅在显式
// 允许时才能修改变量。与 C 语言中宏完全任意不同，卫生宏更受控，编译器支持更好，并具有
// 更好的类型检查。宏类似于内联函数，编译器会将代码与宏功能内联。任何带有反引号的内容都
// 是宏之外的外部作用域中的内容。在这种语言中，宏的工作方式类似于 Lisp 中的卫生宏：局
// 部变量在局部可用，如果宏引用外部作用域中的内容，需要使用反引号 ` 标记该变量。变量不
// 是唯一可以用反引号 "`" 标记的代码片段。你还可以反引号返回值和 defer 语句。你不能反
// 引号 continue、break 或 remove 语句。反引号返回值意味着宏从外部作用域返回。在此示
// 例中，宏中的反引号 return 从外部函数返回一个字符串值。
//
//  def func(void) #macro {
//      let a = "local variable inside macro" // 宏局部变量，不会污染外部作用域
//      `a += 10 // 操作外部作用域中的变量
//  }
//
//  def foreach(*list list, anycode code) #macro {
//      let iter = list
//      let i = 0
//      for item != null {
//          let `it = iter.data
//          let `it_index = i
//          %% code
//          iter = iter.next
//          i += 1
//      }
//  }
//
//  def func(>> int) #macro {
//      `defer prinf("defer inside macro")
//      if `a < `b {
//          `return "return from outer function"
//      }
//      return 1
//  }
//
// 宏可以接受 anycode 作为参数，并可以在宏内部进行扩展将代码插入到宏体中。与普通函数
// 一样，可以从宏返回值。通过宏参数传递内联汇编寄存器，可以通过参数 regname 传递寄存
// 器名称。
//
//  def func(anycode c) #macro {
//      ''' c
//      ''' c
//      ''' c // 将代码 c 插入到宏中三次
//  }
//
//  def func(int a int b >> int) #macro {
//      return a > b ? a : b
//  }
//
// 宏可以嵌套。你可以在另一个宏中调用宏。有一个宏限制，意味着你可以生成的宏调用次数有限
// 制。如果你递归调用宏（例如，创建一个 fibonacci 宏来递归调用 fibonacci），这会导致
// 编译器错误，提示你达到了宏限制。宏限制默认为 1000。
//
//  def nested_macro(void) #macro {
//      prinf("nested macro")
//  }
//
//  def func(void) #macro {
//      prinf("upper macro")
//      nested_macro()
//  }
//
//  def fibonacci(reg a >> reg) #macro {
//      if a <= 1 return a
//      return fibonacci(n - 2) + fibonacci(n - 1)
//  }
//
// 程序最基本的元素只有：
//  变量，其中编译时已知的变量称为常量
//  类型，类型是一种特殊的变量，该变量的类型为 anytype，类型可以是编译时已知的，也可以处理一个运行时才已知的类型
//      inttype // 一个有符号整数类型，i08 i16 i32 i64 i128 i256 i512 int raw_int
//      regtype // 一个无符号整数类型，r08 r16 r32 r64 r128 r256 r512 reg raw_reg
//      flotype // 一个浮点类型，f08 f16 f32 f64 ...
//      dectype // 一个定点类型，d08 d16 d32 d64 ...
//      comtype // 一个复数类型，c08 c16 c32 c64 ...
//      integer // 一个整数类型，包括有符号和无符号 inttype + regtype
//      numeric // 一个数值类型，包括整数类型、浮点类型、定点类型、复数类型
//      anytype // 一个具体类型
//      anycode // 一个代码片段
//      settype // 一个集合类型
//      maptype // 一个映射类型
//      statype
//      arrtype
//      strtype
//      quetype
//
//  参数化类型，一个返回类型或参数化类型的函数
//  def func(&type a b >> type) { ... }
//  def type $(anytype T U, int SIZE, const C) { ... } // C 可以是常量，也可以是编译时已知类型
//
// 定义类型参数（generic type parameter）和常量参数（compile time const parameter）
//  $T $U
//  $(anytype T) $(anytype U)
//  $(inttype I)
//  $(flotype F)
//  $(numeric N)
//  const C
//  const int C
//  const string S
//  const point POINT
//
// 下划线保留字：
//  __file__
//  __line__
//  __name__
//  __func__
//  __retp__
//  __args__
//  __argv__
//  __field__
//  __type__
// 编译时指令： #label_name 定义标签名称
//  PRH_TCPA_#(OPEN_REQ) #{int} #{if} ${int} ${if} #'operation
//  global.override_name 在局部作用域中访问局部作用域中被局部作用域覆盖的名称
//  global.std 访问当前文件全局作用域中的名称 std，一般名称与名字空间名称是隔离的
//  ::namespace::subspace::name 访问全局作用域中定义的名字空间中的名称
//  std::print 访问全局作用域中名字空间 std 中的名称 print
//  static expr
//  static if
// 标签扩展：
//  def spco_yield(void) #macro {
//      yield = @> // 引用下一个匿名标签
//      goto lable_return
//      @@: // 匿名标签
//  }
// 符号属性，包括函数、类型、变量的属性名称等
//  alignas(n) forcedalignas(n) // forcedalignas(n) 不会被 packed 属性抑制
//  timesof(n) // 结构体是 n 的倍数
//  "fastcall" "cdecl" "stdcall" "strict" "nacked"
//  "nonzero" "nonalls" "zeroinit" "packed"
//  @test 是一个测试函数，执行 ycc test 命令时执行的函数
//  @cold 是一个极少调用的函数
//  @init 是一个程序开始时调用的函数，在主函数之前调用
//  @fini 是一个程序退出是调用的函数，会在主函数退出后调用
//  always set 函数输出参数必须总是设置
// 内置函数：
//  abort() panic()
//  assert(expr)
//  resert(expr)
//  devel { stmt ... }
//  devel print print_e print_d print_i
//  devel prinf prinf_e prinf_d prinf_i
//  devel prerr
//  alignof(vsym) sizeof(expr) typeof(expr)
//  copyof(vsym) moveof(vsym) zeroof(vsym) fillof(vsym)
// 预定义类型
//  this 当前函数（当前函数的地址）或当前结构体，不提供任何面向对象的特殊含义，但匿名类型需要用
// 特殊操作符
//  (&) (*) (**) (*&) (**&) (&1) (&2) (*&1) (*&2)
//  r32 turns = 16 and <= elems / count
//
// 基本类型，定义在 type 代码包中：
//  bool null none byte char rune string errno struct "32-byte" i32 r32 int reg sys_int sys_reg sys_reg struct i struct u struct p
//  i08 i16 i32 i64 i128 int <32>int <64>int <128>int (b w d q x y z p r) byte word double-word quad-word xmm-word ymm-word zmm-word
//  r08 r16 r32 r64 r128 reg <32>reg <64>reg <128>reg ...
//  f08 f16 f32 f64 f128 float <32>float <64>float <128>float
//  d08 d16 d32 d64 d128 decimal <32>decimal <64>decimal ...
//  c08 c16 c32 c64 c128 complex <32>complex <64>complex ...
//
//  eint e08s e16s e32s e64s esaw
//  ereg e08r e16r e32r e64r eraw
//
//  bool byte char string none null true false def error
//  i08 i16 i32 i64 i128 i256 i512 int imt // 面向系统、机器、硬件编程，需要使用 raw.int 和 raw.reg
//  r08 r16 r32 r64 r128 r256 r512 reg rax // 编写上层应用，一般只需要使用 int 和 reg，reg.ptr raw.ptr
//  f08 f16 f32 f64 f128 f256 f512 float double // f16.16
//  m08 m16 m32 m64 m128 m256 m512 decimal
//  c08 c16 c32 c64 c128 c256 c512 complex
//
//  32iB    32iH    32iN   32iL    32iX    32iY    32iZ    32iR
//  32rB    32rH    32rN   32rL    32rX    32rY    32rZ    32rR
//  3.14fB  3.14fH  3.14f  3.14fL  3.14fX  3.14fY  3.14fZ
//  3.14pB  3.14pH  3.14p  3.14pL  3.14pX  3.14pY  3.14pZ
//
//  32ib    32i2    32i4   32i8    32ix    32iy    32iz    32ir     // 单个i是虚数单位（或可使用j表示）
//  32rb    32r2    32r4   32r8    32rx    32ry    32rz    32rr
//  3.14fb  3.14f2  3.14f  3.14f8  3.14fx 3.14fy  3.14fz
//  3.14db  3.14d2  3.14d  3.14d8  3.14dx 3.14dy  3.14dz
//
//  32hh     32h     32l     32ll     32lx    32ly     32lz     32lr
//  32uhh    32uh    32ul    32ull    32ux    32uy     32uz     32ur
//  3.14fhh  3.14fh  3.14fl  3.14fll  3.14fx  3.14fy   3.14fz   3.14f
//  3.14dhh  3.14dh  3.14dl  3.14dll  3.14dx  3.14dy   3.14dz   3.14d
//
//  8-bit   16-bit  32-bit  64-bit  reg     rax     128-bit 256-bit 512-bit
//  32hh     32h     32d     32l   32 32i  32z  32L     32X     32Y     32Z
//  32rhh    32rh    32rd    32rl    32r   32rz 32rL    32rX    32rY    32rZ
//  32hhf    32hf    32df    32lf    32f   32zf 32Lf    32Xf    32Yf    32Zf
//  32hhm    32hm    32dm    32lm    32m   32zm 32Lm    32Xm    32Ym    32Zm
//  32hhj    32hj    32dj    32lj    32j   32zj 32Lj    32Xj    32Yj    32Zj
//  32T_kg  32T_km  32T_light_year
//
//      b h d l L X Y Z T_
//      i r f m j
//
//  i16.le i32.le i64.le int.le imt.le
//  i16.be i32.be i64.be int.be imt.be
//  r16.le r32.le r64.le reg.le rax.le
//  r16.be r32.be r64.be reg.be rax.be
//
//  i<1> i<2> i<4> i<8> i<x> i<y> i<z> int i<rax> // <> 中可以是单个数值或标识符
//  r<1> r<2> r<4> r<8> r<x> r<y> r<z> reg r<rax>
//  f<1> f<2> f<4> f<8> f<x> f<y> f<z>
//  d<1> d<2> d<4> d<8> d<x> d<y> d<z>
//  c<1> c<2> c<4> c<8> c<x> c<y> c<z>
//
//  1 2 3 4 8 x y z p m
//  vec2 vec3 vec4
//  mat2 mat3 mat4
//  m2x3 m2x4
//  m3x2 m3x4
//  m4x2 m4x3
//
//  predefined header types
//  vew`array   arriew      std.array_view    array_view
//  fix`array   arrfix      std.array<fix>    fixed_array!<int>      ::point !cond ? {10, 20} : {30, 40}
//  fit`array   arrfit      std.array<fit>    inplace_array!<int>
//  dyn`array   arrdyn      std.array<dyn>    array!<int>
//  dde`array   arrbdi      std.array<bdi>    bdi_array!<int>
//  vew`string  striew      std.string_view   string_view
//  fix`string  strfix      std.string<fix>   string!fix
//  fit`string  strfit      std.string<fit>   string!fit
//  dde`string  strbdi      std.string<bdi>   string!bdi
//  dyn`string  string      std.string
//
//  rem res rim ron rou rut ra re rf ri rl ro rs rv
//  pointer
//  raw pointer
//  unsafe pointer
//  register
//  address
//  reference
//  handle
//  descriptor
//  iterator
//  cursor
//  indicator
//  marker
//  arrow
//
//  俩值 叁值 字符 字串 空值 未定 真 假 左 中 右 常 单 双 四 八 大 巨 超 字 机
//  类型大小    单字节  双字节  四字节  八字节  16字节  32字节  64字节  语言指针大小 机器寄存器长度
//  无符号类    字节    双字    四字    八字    十六    三二    六四    正数/字长   机器字长
//  有符号类    小整    短整    宽整    长整    大整    巨整    超整    整数        机器整数
//  定点类型    小定    短定  宽定/定点 长定    大定    巨定    超定
//  浮点类型    小浮    短浮  宽浮/浮点 长浮    大浮    巨浮    超浮
//  复数类型    小复    短复  宽复/复数 长复    大复    巨复    超复
//
//  泛参
//  具体类型 泛化类型 泛型正数 泛型整数 泛型浮点 泛型定点 泛型复数 泛型常数
//  泛型数组 泛型字串 泛型列表 泛型队列 泛栈类型 泛堆类型 泛型集合 泛型映射
//  泛型视图 泛型切片 泛型元组 数值类型 基础类型
//
//  int // signed register size integer
//  reg // unsigned register size integer // 使用 @ 开始的标识符可以转义关键字 @int @reg
//  sys_int // real architecture register size signed integer
//  sys_reg // real architecture register size unsigned integer
//  bool byte char error float decimal complex
//  array string slice
//
//  s01 s02 s04 s08 s16 s32 s64
//  b01 b02 b04 b08 b16 b32 b64
//  f01 f02 f04 f08 f16 f32 f64
//
//  1s  2s  4s  8s  128s  256s  512s
//  1b  2b  4b  8b  128b  256b  512b
//  1f  2f  4f  8f
//  1d  2d  4d  8d
//  1c  2c  4c  8c
//
//  08`     // r08 unsigned integer 单字节
//  16`     // r16 unsigned integer 两字节
//  32`     // r32 unsigned integer 四字节
//  64`     // r64 unsigned integer 八字节
//
//  08` int // i08 signed integer
//  16` int // i16 signed integer
//  32` int // i32 signed integer
//  64` int // i64 signed integer
//
//  vx`     // xmm i128 signed integer 16字节  128位
//  vy`     // ymm i256 signed integer 32字节  256位
//  vz`     // zmm i512 signed integer 64字节  512位
//
//  08` float f08         08` decimal d08         08` complex c08
//  16` float f16         16` decimal d16         16` complex c16
//  32` float f32         32` decimal d32         32` complex c32
//  64` float f64         64` decimal d64         64` complex c64
//  vx` float ffx f128    vx` decimal ddx d128    vx` complex ccx c128
//  vy` float ffy f256    vy` decimal ddy d256    vy` complex ccy c256
//  vz` float ffz f512    vz` decimal ddz d512    vz` complex ccz c512
//
//  .digit 表示一个十进制数
//  ident` 表示是类型名称 ident<>
//  .ident = expr 表示成员赋值
//  a.ident (expr).ident() 表示成员访问，包括访问名字空间中的符号
//  ::ident 访问类型成员
//
// 简洁尽量实现使用最少字符
//  布尔类型    布尔常量    空值    字符类型    字符串类型
//  'B          @t  @f      @z      'c          's
//  bool        true false  null    char        string
//  单字节  双字节  四字节  八字节  指针或向量大小
//  '1      '2      'i      '8      'j      sys_int      有符号整数
//  'b      'w      'u      'q      'p      sys_reg    无符号整数
//  f08     f16     'f      'g      'x 'y 'z            单精度/双精度/128-bit xmm/256-bit ymm/512-bit zmm
//  i08     i16     int     i64     'j      sys_int
//  r08     r16     r32     r64     'p      sys_reg
//
// 类型信息：type|flag
//  i08 ~ <128>int      0   ~   15
//  f08 ~ <128>float    16  ~   31
//  d08 ~ <128>decimal  32  ~   47
//  c08 ~ <128>complex  48  ~   63
//  string 64 array 65 slice 66 view 67 struct 68 sumt 69 func 70
//  int/sys_int: ixx|int: 1
//  reg/sys_reg: ixx|reg: 1
//  ptr/sys_reg: uxx|ptr: 1
//  bool: r08|bool:1
//  null: r08|null:1
//  char: r32|char:1
//  errno: int|errno: 1
//  enum: ixx|enum: 1
//
// rax rbx rcx rdx rbp rsp rsi rdi rlr rip rpc
// bax bbx bcx bdx bbp bsp bsi bdi blr bip bpc
//
//                                          arch-32     arch-64 small memory range app  arch-64 large memory range app
//  int - pointer size signed type          32-bit      32-bit                          64-bit
//  reg - pointer size unsigned type        32-bit      32-bit                          64-bit
//  ptr - pointer type                      32-bit      32-bit                          64-bit
//  sys_int - system register size type     32-bit      64-bit                          64-bit
//  sys_reg - system register size type     32-bit      64-bit                          64-bit
//  sys_reg - system register width pointer 32-bit      64-bit                          64-bit
//
// 类型约束：
//  Any Integer Float Unsigned Decimal Complex BasicType AnonyType NamedType GimplType
//
// 类型字面量（TypeLit）包括基本类型（BasicType）、匿名类型（AnonyType)、命名类型（NamedType）、实列化类型（ImpledType）。
//  any          // basic_type + anony_type + named_type + gimpl_type
//  basic_type   // numeric + string
//  numeric      // integer + float + decimal + complex
//  integer      // 枚举类型 bool null byte rune errno strt i08~i512 r08~r512 int reg
//  instant_type
//  generic_type
//
// 函数参数中的类型参数，重载操作符 == 可以用来比较类型：
//  def GetType(anytype T anytype U return anytype) {
//      anytype a = T
//      if typeof U == i64 { a = U }
//      return a
//  }
//  def calc($T a $(float U) b T c U d return T)
//  def calc($T a $(float U) b GetType(T, U) c return GetType(T, U))
//  def calc([const N]$T a) { prinf("size % % type %", typeof N, N, T) }
//  def calc([const int N]$T a) { ... }
//  var a = {1, 2, 3, 4}
//  calc(a)
//  def calc($T a T.K key T.V value) // 类型 T 必须包含 K 和 V 类型
//  def calc($T a) static has_vector_fields(T)
//  def has_vector_fields(anytype t return bool) {
//      return t.hasfield(float x) && t.hasfield(float y) && t.hasfield(float z)
//  }
//
// 结构体中的类型参数，类型参数和常量参数仅存在于编译时，不占用结构体变量的运行时内存：
//  def type $(const C) { int a }
//  let type(42) a = undefined
//  var x = 2
//  let type(x) b = undefined // 错误，x 不是常量
//  def y = 3
//  let type(y) c = undefined // 正确，y 是常量
//  def type $(anytype T) { T data }
//  let type(int) a = undefined
//  def type $(anytype T T C) { T data } // 成员名称 data 不能与 T 或 C 重名
//  let type(int, 3) a = undefined
//  prinf("type % C %", a.T, a.C)
//
// 递归类型：
//  def FooType $(anytype T (T a return int) F) {}
//  def BarType $(anytype T) { def [FooType(BarType(T), BarFunc)] type }
//  def BarFunc(BarType($T) a return int) { return 42 }
//
// 类型实例化，已经访问类型的成员
//  array(3, int)
//  array(3, array(8, float))
//  def [array(3, int)] int_array
//  def [int_array.T] elem_type
//  offsetof int_array.capacity
//
// 复合类型和匿名类型：
//  int  r16  f64  Point  MyInt
//  *int *r16 *f64 *Point *MyInt
//  [2]int [2]r16 [2]f64
//  *[2]int *[2]r16 *[2]f64
//  *int *r16 *f64 *Point
//  *[2]int *[2]r16 *[2]f64
//  (int a b) (int a b int) (void) (void int) 参数必须带名称，返回值是一个类型列表不能带名称，函数如果没有参数必须带void
//  (Point p float factor) (Point p) (Point(N, T, U) p)
//  Function   (void)  (int) (def point float factor return point)
//      (void) 没有参数，没有返回值，空括号 () 表示没有参数的函数调用
//      (return int) 没有参数，单个返回值，参数不能省略，如果没有参数必须声明为void，而返回值可以没有
//      (return int string) 没有参数，多个返回值，return 之后为了清晰只罗列类型名称
//      (int a return int)
//      (int a b)
//      (def point float factor) 结构体默认传递地址，因此不需要显式指定指针类型，如果不希望对象被函数修改，需要在调用前先拷贝
//      (int a b yield int i def ptr return int) 带有协程中间结果的函数
//      (int a b return int) [capture d] 带有捕获参数的闭包函数，闭包函数是在定义时一次性生成的，闭包参数只要名字相同且能完成函数内部的操作就没有问题
//      定义一个指针类型：Calc (int a b int)
//      声明一函数字面量：extern calc(int a b int)
//      声明一个函数指针：extern calc Calc
//      定义一函数字面量：calc (int a b int) { return a + b }
//      定义一个匿名函数：(int a b int) { return a + b }
//      定义一个函数指针；calc_ptr Calc calc
//      定义一个函数指针：calc_ptr Calc (int a b int) { return a + b }
//      给一函数指针赋值：calc_ptr = calc
//      给一函数指针赋值：calc_ptr = (int a b int) { return a + b }
//  Tuple 元组补充结构体表达不了的一些东西（一个类型列表）
//      {int int}            结构体不能同时定义两个同类型的内嵌字段，等价于结构体 {int ${0} int ${1}}
//      {this int int int}   结构体不能内嵌一个指针类型，等价于结构体 {this ${0} int ${1} int ${2} int ${3}}
//      {int [3]int {int a, b}}
//      def data {this int int int} 元组成员的命名，可以延迟到使用时
//      let ptr, a, b, c = data {this, 1, 2, 3}     // 可以使用 ptr a b c
//      let _, a, _, b = data {this, 1, 2, 3}       // 可以使用 a b，第一个成员只能使用 this 初始化，否则报错
//      let data = data {this, a = 1, b = 2, 3}     // 可以实现对元组的修改 data.a = 10  data.b = 20
//      let data = data {this, 1, 2, 3}             // 可以使用 data.0 data.1 data.2 data.3
//      def data = {this, a = 1, b = 2, 3}          // 可以实现对元组的修改 data.a = 10  data.b = 20
//      def data = {this, 1, 2, 3}                  // data.0 不能修改 data.1 = 10  data.2 = 20
//  Enum 枚举类型，只能表示整数常量，枚举是结构体模板的一种特殊形式，枚举类型可以表示一个负数
//      (r08 RED = # * 2 YELLOW BLUE) // enum/# 是枚举元素的索引值
//      (int red yellow blue)
//      (i08 red green blue)
//      color (int red green blue) // 定义一个枚举类型
//      #color = (int red green blue) red // 定义一个常量
//      #color = color.red // 定义一个常量
//      color = (int red green blue) red // 定义一个变量
//      color = color.red // 定义一个变量
//  Interface // 接口不能声明为空，必须包含成员函数声明，也只能包含成员函数声明或内嵌接口，接口是一个没有成员只有静态数据的结构体，接口声明也只是结构体模块的一种特殊形式
//      $p { (*p int size return int) read (*p return int) get } // 允许使用关键字 this 定义 $this，然后参数声明使用 (this int size return int)
//  Struct 表示定义一个类型
//      def empty {}
//      { int a b } {1, 2}
//      { (this int a b int) calc }
//      $(anytype t u, int size) { [size]t a u b }
//  常量类型，可以表示任意常量，包括结构体常量，常量类型定义一个对应类型的常量值，是一个值不是类型
//      const f16 PI = 3.14
//      const PI = 3.1415926
//      const { int a float b string c Point p } HI = { a 1 b 3.14 p(10, 30) }
//      const HiData HI = { a(MAX_SIZE) b(3.14) c("hello") p{10, 30} } // 基本类型、结构体、复合类型的初始化怎么统一 ???
//      const (int a b return int) FN = calc_func
// 定义一个类型参数列表
//      Test $T $int a $string b {}
//      Test(Type, 1, "hello")
// 复合类型，匿名类型也可用于复合类型声明，不必先定义新命名类型再定义复合类型：
//      指针                数组                数组的指针          指针的数组
//      *int                [2]int              *[2]int             [2]*int
//      *f64                [2]f64              *[2]f64             [2]*f64
//      **int               [2][3]int           **[2][3]int         [2][3]**int
//      **f64               [2][3]f64           **[2][3]f64         [2][3]**f64
// 命名类型单指用户定义的类型，虽然基本类型也都是有名字的：
//  MyInt int
//  Func (int a b int)
//  Func (void) 参数为空，返回为空
//  Func (return r32 bool) 参数为空，返回u32和bool
//  Method (Point p float factor)
//  Data { int a b }
//  Oper $T $(*T p int a b int) calc {}
//  Color $int {RED YELLOW BLUE}
// 函数包含参数和捕获，函数调用时需要给参数提供实参而捕获不需要：
//  (int a b int) [m] { ... }
//  (Point p float factor float) [m] { ... }
// 定义模板类型，模板类型都是命名的，如果模板是基本类型，则需要使用常量进行实例化：
//  Ptr $T { *T p }
//  Pfp $T { **T pp)
//  Array $T $int size { [size]T a }
//  Slice $T { *T a int len }
//  Map $K $V { []{K key V value} slice }
//  Point ${num} T { T x y } // 只能给结构体定义模板，接口和函数都不能定义模板，但是模板类型可以作为函数的接收类型
//  Triple $T $reg size { [size]T a U b }
//  length (Point($T) p T) { return p.x * p.x + p.y * p.y }
//  size (Triple($int N, $T, $U) p int) { return N + sizeof(T) + sizeof(U) }
// 模板类型实例化：                                                      代码中仅允许使用这种简化的形式
//  ptr(int) ptr(ptr(int))                                              int* int**              type::int* int.type::ptr
//  array(int, 3)                                                       int[3]                  int.type::array(3)
//  slice(int)                                                          int.slice               int.type::slice
//  map(string, int)                                                    string.map(int)         string.type::map(type::int)
// 指针的指针，指针的数组：
//  ptr(ptr(int))                                                       int** int**
//  array(ptr(int), 3)                                                  int*[3]
//  slice(ptr(int))                                                     int*.slice
//  map(ptr(string), int)                                               string*.map(int)
//  map(string, ptr(int))                                               string.map(int*)
// 数组的指针：
//  ptr(array(int, 3))                                                  int[3]*
//  ptr(slice(int))                                                     int.slice*
//  ptr(map(string, int))                                               string.map(int)*
//  ptr(array(ptr(int), 3))                                             int*[3]*
//  ptr(slice(ptr(int)))                                                int*.slice*
//  ptr(map(ptr(string), int))                                          string*.map(int)*
//  ptr(map(string, ptr(int)))                                          string.map(int*)*
// 数组的映射：
//  map(array(int, 3), int)                                             int[3].map(int)
//  map(slice(int), int)                                                int.slice.map(int)
//  map(map(string, int), int)                                          string.map(int).map(int)
//  map(array(ptr(int), 3), int)                                        int*[3].map(int)
//  map(slice(ptr(int)), int)                                           int*.slice.map(int)
//  map(map(ptr(string), int), int)                                     string*.map(int).map(int)
//  map(map(string, ptr(int)), int)                                     string.map(int*).map(int)
//  map(string, array(int, 3))                                          string.map(int[3])
//  map(string, map(string, int))                                       string.map(string.map(int))
//  map(string, slice(int))                                             string.map(string.map(int))
//  map(string, array(ptr(int), 3))                                     string.map(int*[3])
//  map(string, slice(ptr(int)))                                        string.map(int*.slice)
//  map(string, map(ptr(string), int))                                  string.map(string*.map(int))
//  map(string, map(string, ptr(int)))                                  string.map(string.map(int*))

// 定义命名类型，类型必须提前声明
//
// 括号内表达式是一个类型或类型列表或者是void：
//      如果前面是一个类型，则表示类型实例化，怎样区分成员函数的接收参数（参数列表中的第一个标识符是变量而不是类型!!!!）
//      如果是一个操作符，报错
//      如果是一个非类型标识符，表示是一个函数参数部分的声明
//      如果是一个字面常量，报错
//
// 括号内表达式如果是一个值或者为空：
//      如果前面的表达式是一个操作符，那么值用于操作符求值，空则报错
//      如果前面的表达式是一个类型，值是常量且类型是接受该常量类型的模块则进行类型实例化，否则报错
//      如果前面的表达式是一个变量，则进行函数调用
//      如果前面的表达式是一个常量，则报错
//
// 定义一个与 C 语言兼容的函数，新语言的目标之一是统一所有平台上的调用约定的一致性，C 语言可以通过新语言的基础设施调用
// 新语言的函数。
//      def calc @cdecl void (int a b c, point x y, *point)
//      def calc $[cdecl] (int a, int b, return int)
//
// #if 1
// 参数传递，传值表示不修改实参，传指针表示修改实参
//  1.  传值不修改实参，函数的参数不能修改，也不能取地址
//      def f(int a) // 当正真是传值时，形参可以直接修改，但是为了语义一致性，规定不能修改形参
//      def f(vec4 point) // 当大于两个指针空间大小时，会传指针，此时不能修改形参
//      如果要像 C 一样修改参数，可以手动创建一个新的同名变量，覆盖参数的定义：
//      To mutate the procedure parameter (like in C), an explicit copy is required.
//      This can be done through shadowing the variable declaration.
//      def f(int a) { let a = a a = 1 }
//  2.  传指针修改实参，但是函数形参即不能修改，也不能取地址
//      def f(*int a) // 可以修改 *a 的值，但不能修改 a 的值，也不能取 a 的地址
//      def f(**int a) // 可以修改 *a 和 **a 的值，但不能修改 a 的值，也不能取 a 的地址
// 寄存器的使用，有一组固定的参数寄存器，剩余的参数寄存器和返回值寄存器可以自由当作表达式中间结果用
// #else
// 参数传递，一个参数至少占一个寄存器，占据不大于两个指针空间的结构体传值也占一到两个寄存器，其他都往后
//  1.  & 表示不修改实参，不大于两个指针空间的类型传值，其他传指针，不能对函数参数取地址
//      def f(int a) { print(a) 单独的 a 表示一个具体值 } // 所有基本类型都不需要声明成 & 前缀的形式
//      def f(&int_type a) { print(a) } // 任何其他类型，包括基本类型的别名，都需要使用 & 前缀的形式
//      def f(&*int p)
//      def g(&mat a) { print(a.m[0][0]) 单独的 a 表示一个具体值，rawtype(a) 仅对实际传递指针的情况有效 }
//          int a           f(a)
//          *int p = &a     f(imm p)
//  2.  * 表示会对实参进行修改，都传指针，不能对函数参数取地址
//      def h(*int a) { *a = 1 }
//      def l(&*int a);
//      def k(**int a);
//          int a           h(mut a)
//          *int p = &a     h(p)    l(p)
//          **int q = &p            k(q)
//  3.  & 参数不能传给 * 参数，* 参数可以传给 & 参数
//      def h(*int a) { f(a) 单独的 a 表示一个指针值 }
//      def h(*mat a) { f(a) 单独的 a 表示一个指针值 }
// #endif
//
(&point) // 不修改实参，大于两个指针传地址，只是临时拷贝一份局部变量给函数用
(*point) // 指针，修改实参
(^point) // 指针，可能被硬件或其他线程并行修改
(point.struct) // 以一元操作符 : 开始的名称是类型名
(int a) // 不修改实参
(*int a) // 指针，修改实参
(&int a) // 指针，可能被硬件或其他线程并行修改
// 逗号只能出现在 {} 或 [] 或 let 表达式中，不能出现在 () 中，避免与函数类型和函数调用冲突
(point point camera camera) // 括号 () 中出现逗号必然是函数声明，只有函数类型声明和函数调用中才能包含逗号
(typexpr ...)
// 函数的声明，定义函数，定义函数类型变量，函数类型字面量遇到 =、{、def、pub、let、换行符（读取小括号对之后的换行符）就会结束
def calc(void) { } // 同一行有开始大括号，表示定义一个函数字面量
def calc(int a) { }
def calc(type!int) { }
def calc(int a, &int x &float y &error) { }
def calc(void) = { } // 同一行有等号，表示定义一个函数指针变量
def calc(int a) = null
def calc(&int) = null
def calc(void) // 同一行没有大括号和等号，表示一个函数字面量的声明
def calc(int a) // 函数声明以等号（=）、开始大括号（{）、def 关键字、或换行结尾
def calc(int a, &int float)
let calc(int a) = null // 定义局部函数指针变量
let calc(&int) = null
let calc(int a, &int float) = null
let calc = (void) { } // 没有参数，也没有返回值
let calc = (&int) { }
let calc = (int a) { } // 定义函数指针变量，当函数类型前面没有函数名称时，必须使用特殊形式
let calc = (int a, &int float) { } // (int a) 表示没有返回值 (int a, &int float) 表示有返回值，且返回值不能为空
let calc = (int a, &int float [a b]) { }
let calc = (int a, &int) { }
using func_type (void) // 定义函数类型别名，当函数类型前面没有函数名称时，必须使用特殊形式
using func_type (&int float or error)
using func_type (int a, &int float)

// 让类型字面量和复合常量字面量表示唯一，其他都必须为之让路
// 函数类型字面量，“开始小括号 + 结果为类型的表达式” 表示函数类型的开始，函数复合常量是函数类型字面量 + { stmt ... }
(void) // void 表示没有参数，也没有返回值
(return int) // 返回 int，当有返回值时才需要 return 关键字
(return int, string, point) // 返回 int string point
(return int, float)
(return int, float, error)
(return int x, float y, or error)
(return (return int a), float)
(return (return int), float)
(return (return int) a, float b, or error)
([int x, int y, float z], return int x, (return int, or none) y, float z, or error)
([int x, int y, float z], return int, float)
(int a, return int) // 返回 int
(int a) // 没有返回值，不需要 return 关键字
(int _) // 匿名参数
(int) // 报错，参数名不能是关键字
(int argc, []string argv, return int)
(point p, int a, return int) // 返回 int
(point p, int a, return int) // 命名与类型同名的参数，不能写成 point point，两个类型名将触发返回值的声明的开始
(point p, int a, return int) // 简写形式，除了预定义类型参数类型名必须使用~前缀区分
(camera, point)
(camera c, point p)
(point.struct) // 函数声明优先识别为类型，函数体内优先识别为变量名
(point p) (point p = expr) // 简写形式，使用 point` 避免与表达式语法冲突
(*camera camera, *point point) (*camera, *point)
(*point point)
(*camera camera, point point) (*camera, point)
(*camera point) // 除了预定义类型参数类型名必须使用~前缀区分
(*point point, point a)
(*camera c, *point p)
(camera c, *point p)
(*point p)
(int a)
(int a, int b = 32, int c, float d)
(int a, int b, [int, point], return int, point)
(int a, int b, &int count, return point, float)
(*file? = stdin, point, string name = "root", string mode)
(*file?, point, string name = "root", string mode) func(.name = #, .mode = "rb")
(*file?, point, point origin, string name, string mode, int a, int b, int c, return int, string, float)
(*file?, point, point origin, string name, string mode, int a, int b, int c, return int, string, float)
// 元组类型，以一元操作符 < << <<< ... 开始的表示元组类型的开始
[int] // 特殊情况外不是一个元组，元组必须至少包含两个元素，但仍然可以通过 [int $] 来表示
[int] (x $) // int 成员命名为 x
[int 3] (a b c) // [int int int]，也即定义一个数组
[int point int]
[int point int] (a b c)
[int point int] (_ b _)
[int int string]
[point point]
// 结构体类型字面量，“起始大括号 + 结果为类型的表达式” 称表示结构体的开始
struct {} // 空结构体
{int a} // 如果不使用特殊语法表示类型转换，这里可以解析成将变量 a 转换成 int 类型，然后将其值作为语句块的值
{int a int b}
{int a int b}
{int (a b c)}
{int a int b point o string s}
{int a int b point o string s}
{point point} // 怎么区分是结构体还是元组呢，是元组，因为结构体成员必须声明名称，但这里其实是一样的，因为元组同样可以通过类型名point访问这个成员
{int point} // point 是 int 型类型成员
(r08 red green blue)
(int red green {2} blue)
$(anytype T) { ((*T p, int size) int) read }
// 结构体中的各类成员
//  1. 成员 type field_name field_name
//  2. 位域 type [bits] name [bits] name ...
//  3. 成员别名 type (a | b | c | ...)
//  4. 在大的成员类型内部定义小的联合类型 type name { | type name | type name type name ... | ... }
dt test { // 如何实现跨越对齐边界的位域？？？
    int a int b int c int x the y the z
    int [MASK_BITS] inplace [INT_BITS - MASK_BITS] size // 位域，位域总是无符号类型，即使使用 int 声明，它都是一个无符号类型
    int [1] inplace [signed 31] size // 位域，默认无符号值，有符号需要指定 signed 关键字, 默认不能跨越边界
    r16 [15] flags [>12<] stride [5] data // 必须显示指定跨越边界
    int size.bytes.count.长度.大小 // 成员别名，可以为不同语言提供不同名称
    f64 {data} (
        the d int x,
        int i.j.k int m,
        f32 f f32 g f32 h.p.q,
        byte b r32 u,
        char c
    )
    r32 [align value] (
        the lower,
        r64 large,
    )
    r32 [align value] (lower, r64 large)
    int [union_attrs] {union_name} ([ival_attrs] ival, float [fval_attrs] fval)
}

// 大括号初始化列表，数组/元组/结构体/集合/映射都通过大括号进行初始化
{expr, expr, expr} // expr 绝对不会以类型名称或类型字面量开头
{:1 :2 :3 :4}
|flat_set|{:1 :2 :3}
{"a":1, "b":2, "c":3}
// 模板类型的实例化，不会与元组的 let 赋值冲突，因为元组的赋值必须包含两个元素且用空格分隔 let data(result error) = read_tuple()
array(int, float)
*array(int, 24)
[3]array(int)
*[5]array(int)
[5]*array(int)
// 字面量数组及相关，使用前缀方括号操作符表示数组/集合/映射等类型
//  1.  固定数组，是一个长度在编译时已经确定的数组，[3]int
//  2.  切片，是一个长度在运行时确定的数组，[:]int 。切片像是对固定数组的引用，它不存储任
//      何数据，只是对底层固定长度数组其中一段切片的描述。内部，切片仅仅保存一个数据指针
//      以及切片的长度。空切片 let a [:]int = null 长度为 0 并且不知想任何底层数组，切片
//      可以与 null 进行比较看是否为空，切片只能指向固定数组
//  3.  动态数组，是一个长度可以在运行时改变的数组，[@]int 。动态数组可以 resize 并且通过使
//      用当前的 context 分配器进行内存分配，动态数组有两个内置函数 len 和 cap。
// 区分指向数组的指针，和指向元素的指针，避免错误的使用指向数组的指针当作元素使用，没有取索引
*[N]Type // [N] [] [?] * ** 的排列组合，N 是一个常量表达式，常量表达式会进行编译时即时计算
[*]Type // 指向的内容是一个 Type 类型的数组，长度不定，另外 *Type 表示指向单个 Type 值
*[N]Type // 指向的内容是一个 [N]Type 类型
[*][N]Type // 指向的内容是一个 [N]Type 类型的数组
[N][N]Type
[N]*Type // 固定大小的数据
[:]int // 集合类型
[]|in my_array|int
[]|de my_array|int
[]|my_array|int // 自定义数组类型
[:]|flat_set|int // 自定义集合类型
[string:]int // 映射类型
[string:]|flat_map|int // 自定义映射类型
[string:]*int
*[string:][N]int
*int // 指向 int 的指针
@int // int 型数组的 array_view
[2]int
[_]int
[#]int // 块链
[~]int // 单链表
[=]int // 双链表
[<]int // 三链表
[>]int // 先入先出
[_]int // 先入后出
where [m &a &b] { stmt... } // 捕获参数
FuncTypeLit [m &a &b] { stmt... } // 捕获参数
vsym[i] vsym[i,j] // 变量数组元素
func().[i,j] // 函数返回值数组元素
func().[a:b] vsym[a:b] // 数组切片和字符串切片
if [expr] // 条件匹配语句
for [&it] // 迭代元素捕获
[global] // 全局顶行出现的配置项
[apple]fruit // 初始化变量的同时，定义变量的类型
[apple.physical]
[fruits][]fruit
// 数据生成表达式
[yield a + b for a in array for b in 1 .. 100] // 生成一个整数数组，每个元素的值为 a+b
[yield int a * 2 for a in array] // 带类型转换的生成数组
[yield {to_string(a), a ^ b, a + b == b} for a in array for b in 1 .. 100] // 生成一个元组数组
[yield {name = to_string(a), xor = a ^ b, a + b} for a in array for b in array] // 生成一个元组数组，并为元组的成员命名
[yield |set| a + b for a in array for b in 1 .. 100] // 生成一个集合
[yield |flat_set| a + b for a in array for b in array] // 生成一个 flat_set 集合
[yield |map| a + b : a * b for a in array for b in array] // 生成一个映射
[yield |flat_map| a + b : a * b for a in array for b in array] // 生成一个 flat_map 映射

// 内存分配的类别
//
//  1.  固定大小栈分配
//  2.  程序初始化时的全局分配
//  3.  即用的生存期非常明确的分配，其生存期编译器可以静态推断
//  4.  存在一个周期的可以重用的周期性释放和分配
//  5.  不能通过静态分析推断生存期的分配
//  6.  分配的释放必须早于内存池的释放
//  7.  注意以上类型的相互赋值
//
// https://codeberg.org/ziglang/zig/src/commit/0.15.2/lib/std/heap/SmpAllocator.zig
// 如果你能精心设计分配器接口，代码甚至可以变动更简单。
// 一个不到200行的代码，性能也能与libc相媲美。
// 与 malloc/free 的主要区别是，用户需要自行维护分配长度和对齐要求，
// 而这些信息通常在类型系统中就已经静态可知。

scoped allocation customed_alloc_face {
}

// 数组实现
//
//  数组常量，固定大小，只读，可保存到只读分区，添加 local 限定到函数作用域，用完即丢，
//  不保存到全局只读区。不保存大小，元素个数以及元素的大小都由编辑器记录。
//      def A = [_]int {1, 2, 3, 4, 5}
//      #ARRAY [5]int {1, 2, 3, 4, 5}
//      实现仅保存一个指向第一个元素的指针：
//      [1][2][3][4][5]
//      ^
//
//  固定数组，可写，不保存大小，元素个数以及元素的大小都由编辑器记录。
//      let a = [_]int {u, v, w, x, y, z}
//      $a [6]int {u, v, w, x, y, z}
//      实现仅保存一个指向第一个元素的指针，指针&1表示需要释放：
//      [u][v][w][x][y][z]    [alloc][u][v][w][x][y][z]
//      ^                            ^
//
//  原地数组，大小可变，但容量一旦分配后就不能改变，元素的大小由编译器记录。
//      let a = stack_array_fit(10, int) {a, b, c} // 分配在函数栈上
//      let a = array_fit(10, int) // 拥有10个元素容量的原地数组，使用 talloc 分配
//      [alloc][a][b][c][d][e][f]
//             ^
//      def array_fit $(anytype T) {
//          *T data
//          reg capacity
//          reg size
//      }
//
//  动态数组，其大小和容量都可以动态变化
//      let a = array(10, int) {a, b, c, d, e, f}
//      [alloc][a][b][c][d][e][f]
//             ^
//      def array_dyn $(anytype T) {
//          *T data
//          reg capacity
//          reg size
//      }
//
//  双端数组，两端都可以插入的动态数组
//      let a = array_bdi(8, 10, int)
//      [alloc][a][b][c][d]
//             ^
//      def array_dyn $(anytype T) {
//          *T data
//          reg capacity
//          reg size
//          reg start
//      }
//
//  视图，只读，不拥有内存
//      def view $(anytype T) {
//          &T data // 指向T类型的数组，并且不能修改指向的对象
//          reg size
//      }
//
//  只读范围，不拥有内存
//      def range $(anytype T) {
//          &T begin
//          &T end
//      }
//
//  可写范围，不拥有内存
//      def range_mut $(anytype T) {
//          *T begin
//          *T end
//      }
//
//  数组切片，可写，不拥有内存，相当于不拥有内存的原地数组，可以不实现 slice，直接操作
//  原类型 array_fix array_fit array array_bdi 即可。
//      def array_slice $(anytype T) {
//          [*]T data // 指针的&1被剥离掉
//          reg size
//          reg start
//          reg capacity
//      }
//
//  1. 数组字面量，位于只读分区，添加 local 关键字表示局部与函数作用域的字面量，只能传递给 view
//      array ---->[item][...] // 不保存大小，大小和元素大小由编译器记录，参数传递时可传递给 array_view
//
//  2.  编译时大小固定的数组，即栈上或全局分配的大小固定数组，只读时传递给 view，修改时传递给 slice
//      array ---->[item][...] // 不保存大小，大小和元素大小由编译器记录，参数传递时可传递给 array_view
//
//  3.  拥有内存的数组空间，位于可写分区
//                 [0|int size][byte ...] // size 是整个字节串的最大空间大小
//      [allocator][1|int size][byte ...]
//      alloc_buffer -------->'
//
//  4.  可变大小字符串，这些栈状态结构体都在块作用域结束后自动释放
//
//      def array $type {
//          *type data @from(alloc_buffer);
//          int count;
//      } // array 可以传值
//
//      def d_array { // 双端数组
//          *type data @from(alloc_buffer);
//          int count;
//          int start;
//      }
//
//  5. 视图和分片
//
//      def array_view $type {
//          *type data;
//          int count;
//      }
//
//      def array_slice $type {
//          *type data;
//          int count;
//      }
//
// 字符串实现，字符串总是一个 string view，程序不能修改其指向的内容
//
//  1.  字符串字面量，位于只读分区，添加 local 关键字表示局部与函数作用域的字面量，只能传递给 view
//      string ---->[byte ...] // 不保存大小，常量大小由编译器记录，参数传递时可传递给 string_view
//      print(local "error code: %d", error)
//      def test(const string fmt int a) // 带有 const 的 string 参数，必须传递字面量，const 参数在实际中是一个常量，不占用传参空间
//
//  2.  只读字符串，肯定是固定大小，只不过该固定大小是变量初始化时固定的，不拥有内存
//      指向内容可能指向只读分区，因此 string_view 一定不能修改字符串的内容
//      string_view 观察的内容只能在初始的视察范围内缩小，例如 data 向前移动或 count 减小
//
//      def string_view { // 只读分区和可写分区的字符串都可以传递给 string_view 只读访问
//          *byte data
//          int count
//      }
//
//      def slice { // 可写的字符串切片
//          *byte data
//          int count
//      }
//
//  3.  编译时大小固定的字符串，即栈上或全局分配的大小固定字符串，只读时传递给 view，修改时传递给 slice
//      string ---->[byte ...] // 不保存大小，常量大小由编译器记录，参数传递时可传递给 string_view
//
//      let [_]byte s = "世界"
//      let [1+"世界".size()]byte fixed_string = {}
//      fixed_string.push('a') // 最多只能添加 5 个字节，能添加的字符小于等于 5
//      fixed_string.push("世界")
//
//  4.  拥有内存的字符串空间，位于可写分区
//                 [0|int size][byte ...] // size 是整个字节串的最大空间大小
//      [allocator][1|int size][byte ...]
//      alloc_buffer -------->'
//
//      仅有 alloc_buffer 才实际拥有内存，其他都只是存在于栈空间的状态维持对其的引用。
//      alloc_buffer 保存在所在协程的 buffer_table 中维护，仅在字符串初始化时添加，
//      并在容量扩充时更新地址。不能保存在协程中，如果一旦传递给其他协程，已修改就会导致
//      协程间多线程访问导致高速缓存失效问题。
//
//  5.  可变大小字符串，这些栈状态结构体都在块作用域结束后自动释放
//
//      def string { // string 相当于动态容量字符串，string_slice 相当于固定容量字符串
//          *alloc_buffer data
//          int count
//      } // string 可以传值
//
//      def d_string { // 双端字符串
//          *alloc_buffer data
//          int count
//          int start
//      }
//
//      def init_string(int size return string)
//      def init_string(int size return d_string)
//
//      let string s = init_string(672)
//      let d_string s = init_string(1024)
//
//      初始化一个 string 给定容量后，传递给 slice 处理，即得到一个以当前视角的固定容量的字符串
//      在该 slice 的处理过程中，编译器需要监控程序禁止调用 string 的改变容量的函数。
//      slice.access_begin() slice.access_end() slice.access_begin(string) slice.access_end()
//      在 slice.access_begin() end() 之间不能有可能改变容量大小的函数，当 slice.access_begin()
//      再次修改时，如果修改了容量，必须给 access_begin() 传入参数来更新指针指向值。
//      string_slice 可同时实现动态字符串和双端字符串的固定容量操作功能，当进行更新时，
//      只需要更新 data 指针和 capacity 值。
//
//      def string_slice { // string_slice 相当于 inplace_string，slice 只能在 [data, end) 范围内操作和移动
//          *alloc_buffer data // 只有指向 string/string_double_ended 底层缓冲区时才需要更新
//          int count
//          int start
//          int capacity
//      }
//
//      函数只读取字符串内容，将参数声明为 string_view
//      函数不修改字符串容量，将参数声明为 string_slice
//      函数会修改字符串容量，将参数声明为 string 或 string_double_ended
//
//  10.  错误字符串
//      e_code 是一个确定的 32 位无符号整数，通用错误码
//      E_CODE 是一个与当前应用程序相关的字符串唯一的哈希值，且程序不会存储字符串
//
// 类型唯一识别号，只要保证在当前的程序中唯一。
// 函数参数重载，函数参数类型必须使用命名类型
// 命名空间或名称 N ... E
// 模板实参列表 I ... E
// array<float,4>           =>  ?N5arrayIfLi4EE
// *Type                    =>  ?NP1*4TypeE
// def point { f32 x y }    =>  ?N5pointE
//
//  1.  字符，要么是字节 byte，要么四字节 char
//      \e  退出
//      \d  删除
//      \b  退格
//      \s  空格
//      \t  制表
//      \r  回车
//      \n  换行
//      \'
//      \"
//      \0 ~ \9         数值 0 ~ 9
//      \x00 ~ \xff     数值 0x00 ~ 0xff
//      \{3000}         统一编码字符码点或名称
//      \{ABCDEF12}     统一编码字符码点或名称
//      \{name}         统一编码字符码点或名称
//      ' ' 空格        只能是 0x20 否则报错
//      'c'             整个 'c' 必须在同一行，必须只有三个字符，因此不能写 '\n' 而是直接用 \n
//      'type           类型转换操作前缀
//      ''              空字符，无效语法，报错
//
//  2.  字符串
//      ""  空字符串
//      "abcd\n"
//      "abcd\0"
//      `r"abcd\n"   原始字符串
//      `r8"END
//      原始多行字符串，END 不能非空，否则是单行字符串
//      "END
//      `8"END
//      可包含转义字符的多行字符串，多行字符串的内容不包含 `8"end "end 这两行
//      "END // 最大缩进为 8 个空格，最多去除行首的 8 个空格
//
//  3. 格式化打印
//
//      f-string 格式化字符串
//      "string here {variable here} here {variable here}"
//      variable = "awesome" // f-string 会立即产生字符串
//      print `f"string here {variable} here {variable}"
//
//      t-string 是一个模板对象，会保存需要打印的变量的信息
//      literal part: string here % here %
//      dynamic part: variable variable
//      在最终的字符串输出前，可以对动态部分的变量进行任何处理，例如 sanitize/escape validate transfor
//
//      let user_input = "<script>alert('yo')</script>"
//      let msg = `f"<p>{user_input}</p>"
//      let msg = 't"<p>{user_input | escape}</p>" // 可以做特殊字符转义
//
//  4. 不可恢复错误，无条件语句高效处理
//
//      错误发生时，通过栈展开传递错误，依次检查返回地址将错误传递给第一个感兴趣的主调
//      函数，stack_track_func[retp & 0x02](frame, error);
//      void stack_track_continue(frame *f, prh_error error);
//      void stack_track_error(frame *f, prh_error error);
//
//      主调函处理错误，然后继续传递旧错误或一个新错误
//      call_func() or { /* 处理错误 */ panic(error) }
//
//      错误分为两种，一种普通错误通过函数返回值传递，另一种是不可恢复错误，通过调用链
//      向上退出程序。
//
//  5.  实现标签数组跳转，实现标签传递给函数，让函数返回时跳转
//

def point pragma(zeroinit packed) {
    float x
    float y
}

def record pragma(packed big endian) {
    r16_be          count
    [count]r32_be   array
}

def data {
    int a
    int b
    (int a, int b, &int) f
    (int a, int b, &int) g
}

def user_thread pragma(align line) {
    thrd embed
    *reg thrd_rx_head
    *reg thrd_tx_tail
    bool sleep
}

def routine(*thrd self as *user_thread) {

}

def get ($*T a return int) // 函数参数只能声明类型模板参数
def read ($*T a reg p int n return int) // 函数只有第一个参数才能是泛型类型
def reader $T $get(T) get $read(T) read {} // 在 ${} 表达式中需要省略 def 关键字

def (*$T a return int) get
def (*$T a reg p int n return int) read
def reader $(anytype T get(T) get read(T) read) {}

Data { int a b (int a b int) f g }
Get($*T a int) // 函数参数只能声明类型模板参数
Read($*T a Ptr p int n int)
Reader $T
    $Get(T) get
    $Read(T) read
{}

@type{get} ($*T a int)
@type{get} (${any} *T a int)
@type{read} ($*T a Ptr p int n int)
@type{reader} $T $(@type{get}(T) get @type{read}(T) read {}

Point { float x y }
Data { int a b (int a b int) f g }
Reader $T $(*T p int a b int) calc $(*T p []byte a) get {}
Get ($*T p int)
Read ($*T p *byte buf int n int)
Reader $T $Get(T) get $Read(T) read {}
Reader $T <T>Get get <T>Read read {}
Handle (*HciRxDesc rx_desc r32 ca HciDataType type U line)
hci_rx_buffer_handled_and_free(HciRxDesc rxdesc r32 ca HciDataType datatype U line)
extern L2capConn         *L2capConn
extern L2capCallback     *L2capCallback
extern TcpSocket         *TcpSocket
extern BtStatus          *BtStatus
extern HciGlobal         *HciGlobal
extern HciConnType       *HciConnType
extern HciConnItem       *HciConnItem
extern QueFit
extern QueFix
extern ArrFix
extern ArrFit
extern ArrDyn
extern ArrLax

extern def l2cap_conn
extern def l2cap_callback
extern def tcp_socket
extern def bt_status
extern def hci_global
extern def hci_conn_type
extern def hci_conn_item

def 点 { float x y }
def 数 { int a b }
def point { float x y }
def data { int a b (int a b return int) f g }
def reader $t $(def *t int a b return int) calc $(def *t  def []byte a) get { }
def get ($*t p return int)
def read ($*t p def *byte buf int n return int)
def reader $T $get(T) get $read(T) read { }
def color enum i08 { RED = 1, BLUE = 2, YELLOW = 3 }
def bitvalue enum int { FLAT_BIT1 = 1 << enum, FLAG_BIT2, FLAG_BIT3 }
def tcpaction enum int { TCPA_OPEN_ACCEPT, TCPA_TX_DATA, TCPA_RX_DONE }
def 协程 { r32 rspoffset loweraddr }
def coroguard { r32 lower_guard_word def *coro coro (def *coroguard g int a b int) f g }
def handle(def *hcirxdesc rxdesc r32 ca def hcidatatype type def u line)
def main(int argc **byte argv int)
def scale(def point point int a b)
def calc(int a b int)

def array $(anytype t, int size) {
    [size]t a
}

def array $(anytype a, int size) { // $ 定义一个类型参数 a
    [size]a a
}

def test $(anytype a, b) {
    a a // 指定 a 是一个类型
    b b
}

def test $(anytype t, u) {
    t t
    u u
}

def color enum int {
    red = enum + 1
    blue
    green
    yellow
}

def color (int
    [base_color]
    red = # + 1
    blue
    green
    yellow
)

def test $(anytype T, U, int SIZE, array!(SIZE, T) Array, point POINT) {
    T t
    U u
}

extern def l2capconn         def *l2capconn        def [2]l2capconn
extern def l2capcallback     def *l2capcallback    def [2]l2capcallback
extern def tcpsocket         def *tcpsocket        def [2]tcpsocket
extern def btstatus          def *btstatus         def [2]btstatus
extern def hciglobal         def *hciglobal        def [2]hciglobal
extern def hciconntype       def *hciconntype      def [2]hciconntype
extern def hciconnitem       def *hciconnitem      def [2]hciconnitem
extern def quefit
extern def quefix
extern def arrfix
extern def arrfit
extern def arrdyn
extern def arrdde

def t1 typeof(def int)
def t2 typeof(def *int)
def t2 typeof(def [3]int)
def t3 typeof(def t0)
def t3 typeof(def [3]t0)
def t4 { (int a b return int) f int a b }
def t5 $p { (*p int a b return int) calc }
def t6(int a b return int)
def t7(def point float factor)

def node $(anytype t) {
    this next
    t data
}

def tripple $(anytype t, u, int size) {
    [size]t a
    u b
}

// 分两种错误，错误码非零（errno），返回不能为空值（?*int）
Calc (int a b int errno) // errno is a type with i32
let result calc(1, 2)
if result.errno then panic("%", errno)
let result calc(1, 2) or abort() // let or 语句
let ptr getp() or abort()
let ptr getp()
if ptr.error then abort()

let size f(), g(), 3+2  // let逗号语句
let size if a case 'a' { a } case 'b' { b } else { c } // let 可以让语句产生一个值，默认语句块的值为空
let size a or b         // let or语句
let size a > b then a or b // let then or 语句

def ::std/array // 同一个包名下的源代码，可以分割为多个部分，成员函数例如 push(*std::array *type a) 只能编写在 std 包的 array 源代码部分
import * std/array // 剥去包名，除了有冲突的名称仍然添加包名外，其他名称直接引入，std 包名只能存在于系统标准源代码中
import 3rd lib/array // 文件可提供一个包名，也可以不提供，如果没有提供包名，import 时可以定义一个包名
import std/array // 如果提供了包名，可以使用 def 定义符号别名
def <3rd::array> 3rd_array
def <std::array> std_array

Coro { // 公开函数会公开所有参数涉及的类型，公开类型的字段都是只读的，写操作必须通过公开函数
    r32 rspoffset // 1st field dont move
    r32 loweraddr
    r32 [max_int-1] maxudsize [1] ptr_param
    i32 coro_id
    reg rspoffset
    reg loweraddr
    reg [max_int_bits_minus_1] maxudsize [1] ptr_param
    int coro_id
    reg address
}

def coro {
    r32 rspoffset
    r32 loweraddr
    i32 [31] maxudsize [1] ptr_param
    i32 coro_id
    r32 rspoffset
    int maxudsize
    int coro_id
}

def default_alloc {
    alloc_face based // 一个结构体中只能有一个 based 字段，且必须是第一个字段
}

def coro_guard {
    r32 lower_guard_word
    r32 upper_guard_word
    coro embed
    *coro coro_ptr
    this embed
    this coro_guard
    (int a b, &int) calc
    (*coro) func
}

def 协程 {
    r32 rspoffset
    r32 loweraddr
}

def coro_guard {
    r32 lower_guard_word
    r32 upper_guard_word
    coro embed
    *coro coro
    this embed
    this coro_guard
    (int a, int b, &int) calc
    (*coro p) func
    (*coro_guard, int a b, &int) f
    (*coro_guard, int a b, &int) g
}

def verify(*coro_guard)

CoroGuard { // 内嵌只能内嵌结构体类型，不能是指针
    r32 lower_guard_word
    r32 upper_guard_word
    Coro embed // 不能内嵌两个相同类型
    *Coro coro_ptr
    this embed // 错误，指针不能内嵌
    this coroguard
    (int a b, int) calc
    (int a) print
    (this, int a b, &int) a
    (CoroGuard g int a b int) f, g
    (Coro p) h
    { int a b }
    { int a b } tuple
    $i08 {RED {1} BLUE YELLOW} color
    $int {red {red_enum_value} blue yellow} color
}

Color $i08 {
    RED = enum + 1
    BLUE
    YELLOW
}

Color $int {
    red
    blue = blue_defined_value
    yellow
}

// strict 的枚举类型，可以以继承的形式添加新成员
Color $i08 "strict" { // strict 枚举类型必需为全部枚举手动指定值，并在代码更新时不能修改这些值，以防带来代码版本的不兼容
    RED = 1
    BLUE = 2
    YELLOW = 3
}

BitValue $int {
    FLAG_BIT1 = 1 << enum
    FLAG_BIT2
    FLAG_BIT3
    FLAG_BIT4
}

Main(i32 argc **byte argv i32)
Scale(Point point int a b)
Calc(int a b int)
Array $T $int size { [size]T a }
Color $i08 {RED = 1  BLUE = 2  YELLOW = 3}
BitValue $int {FLAG_BIT1 = 1 << enum  FLAG_BIT2  FLAG_BIT3}

TcpAction $int {
    TCPA_OPEN_ACCEPT
    TCPA_TX_DATA
    TCPA_RX_DONE
    TCPA_CLOSE_REQ
    TCPA_CLOSE_CFM
    TCPA_EPOLL_IND
}

TcpAccept {
    ConoPdata head
    r32 rxbuf_size
    r32 txbuf_size
}

Writer $T
    $(*T p int c) put
    $(*T p Ptr ptr int n int) write
{}

Color $i08 {} // 因为i08是关键字，不能使用关键字定义新的类型参数，因此这里必须是一个常量参数

TypePtr $sum { // enum 用来定义 sum type/tagged union type
    ptr (Ptr)
    null @occupy Ptr 0 // @occupy 只能用于两个元素的enum
}

Token $sum { // enum 定义的是一个联合体类型
    atom {char id}
    oper {char id}
    eof
}

Expr $sum { // enum 定义的是一个联合体类型
    value { int n }
    ident { int id }
    expr {char op Expr lhs rhs}
}

Oper $int -> {int lpri int rpri} { // $int 定义的是一个常量
    ass {'=', 200, 201} // a = 2 + b = 3
    add {'+', 211, 210}
    sub {'-', 211, 210}
    mul {'*', 221, 220}
    div {'/', 221, 220}
    pow {'^', 230, 231}
    dot {'.', 251, 250}
    end {0} // 默认值为零
}

def color enum r08 { // private type
    RED GREEN BLUE
}

pub color enum r08 { // public type
    RED
    GREEN = 1 << enum
    BLUE
}

pub color enum r08 + strict { // strict 枚举类型必需为全部枚举手动指定值，并在代码更新时不能修改这些值，以防带来代码版本的不兼容
    RED = 1
    BLUE = 2
    YELLOW = 3
}

pub color (r08 "strict"
    red = 1
    blue = 2
    yellow = 3
)

def color (r08 [.strict] red blue yellow)

def point {
    float x
    float y
}

pub coro { // 包外访问，结构体成员只读，以下划线结束的成员不可访问
    r32 rspoffset // 名为 rspoffset 的私有成员
    r32 loweraddr // 名为 loweraddr 的私有成员
    i32 [31] maxudsize [1] ptrparam_
    i32 coro_id
}

def point = [3]float // 使用另一个类型定义一个新的类型
pub point = [3]float

def calc(&int) {
    return 0
}

def calc(&int) {
    use "named result" a
    a = 0
}

def calc(&int float) {
    use "named result" a b
    return 0, pi
}

def calc(&int [a]) {
    a = 0
}

def calc(&int float [a b]) {
    return 0, PI
}

def main(int argc, **char argv, &int) { // 相当于定义一个函数类型的常量，函数代码其实就是只读的代码数据，会放到只读分区
    return 0
}

def eat(*lexer l, expr e, &*oper) { // 编译器可以访问到完整代码的函数就是一个常量，而动态加载的函数相当于时一个函数变量（函数指针变量）
    return l.op or e.op
}

def __equal__(string a b, &bool) {
    return a.size == b.size && equal(a.data, b.data, a.size)
}

def color enum r08 { // private type
    red green blue
}

pub color enum r08 { // public type
    red
    green {1 << enum}
    blue
}

def color enum r08 {
    red = 1 green = 2 blue
}

def color enum r08 {
    red = blue_defined_value green blue
}

def color enum {
    red green blue
}

def color enum int {
    red green blue
}

def test $(enum C) {
    int data
}

def #size pragma(runtime) 3.14f // 定义全局常量
def @type std_array // 定义全局别名

def value = a + b // 定义全局变量
def a _ c = read_tuple()

def color (int // 定义枚举类型
    red green blue
)

def record pragma(packed) {
    r08 count
    r32 data
}

def array $(anytype T, reg SIZE) { // 定义结构体类型
    [SIZE]TYPE data
    reg size
}

def array_push(*array self, self.T elem) { // 定义函数
    assert(self.size < self.SIZE)
    self.data[self.size] = elem
    self.size += 1
}

def calc(int a, b, &int) pragma(fastcall align 32) { // 定义函数
    return a + b
}

def calc = (int a, b, &int) pragma(fastcall align 32) { // 定义一个函数指针变量
    return a + b
}

def calc(int a, int b) int
{
    return a + b
}

def transfer(this) { // 定义接口
    (this, int a, b, &int) calc
}

def push(overload) { // 定义显式重载
    array_push
    string_push
}

// 定义类型别名，结构体和元组使用上面的方式定义，禁止使用该方法
using func_type (int argc, **char argv, &int)
using type_of_map |flat_map|[string:int]
using tuple_type [int int float string]
using int_ptr *int
using point_ptr *point
using type_point point
using func_type (int a, &int)
using tuple_type [int float]

def name(int a, &int) { ... }
def name enum { red blue green }
def name enum int { red bule green }
def name enum int [r08 lpri r08 rpri] { ... }
def name enum [r08 lpri r08 rpri] { ... }
def name (r08 red blue green)
def name (int red blue green)
def name (int tie {r08 lpri, rpri} ADD {3, 2} SUB {3, 2})
def name { int a int b }
def name $(anytype T U, const SIZE, int N T VALUE) { ... }
def name $(anytype T) { ... }
def name $(anytype T U) { ... }
def name $(int SIZE) { ... }
def name $(int SIZE, anytype T U) { ... }

def transfer this { // reader writer updater sender receiver transfer
    (this, @byte data, reg size, &reg) send // 传值的 byte 数组，不可修改
    (this, *byte buff, reg size, &reg) recv
    (this) close
}

def test $(anytype T, U, const C, int SIZE) {
    int data
    T t
}

def test $(int SIZE, point POINT) {
    [SIZE]int a
}

def array $(anytype T, int SIZE) SIZE > 0 {
    [SIZE]T a
}

def array $(anytype T, const SIZE) typeof(SIZE) == Integer && SIZE > 0 {
    [SIZE]T a
}

// 定义名字空间，def namespace global 表示没有定义名字空间
def namespace std // def std::array // array 必须是结构体名称，目的是将结构体和对应的函数打包在一起，并没有定义子名字空间

def array<dyn> $(anytype T) {
    *T data
    reg capacity
    reg size
}

def array_push(*array<dyn>!(T), T a) {
    array.data[array.size++] = a
}

// 代码导入
import <array> // 标准头文件不能包含路径名称
import "array" // 用户代码可以包含额外路径名称
import 3rd "array" // 仅当 array 没有定义名字空间时才能提供自定义名字空间
using namespace std // using 仅当前文件作用域可见
using real_std namespace std // 以防两个文件中定义了相同的名字空间
using array_type typename array // 引用类型名称
using name_array array // 默认名称是一个变量名或函数名
using std_array std::array
using std_<name> std::name
using my_int int export // 导出的别名

def @real_std namespace std // 以防两个文件中定义了相同的名字空间
def @array_type typename array // 引用类型名称
def @name_array array // 默认名称是一个变量名或函数名
def @std_array std::array
def @my_int int
def @int_array [3]int

// 定义常量，常量没有地址，只有当赋值给变量时才真正保存到只读数据段（等号左边总是变量）
const SZ 1024 // 类型为 const int
const PI 3.1415926 // 类型为 const float
const 2P 2*PI // 类型为 const float
const PI f64 3.1415926 // 类型为 const f64
const PT point {100, 200} // 类型为 const point
const P3 [_]int {100, 200} // 类型为 const [2]int
const P4 [int int] {100, 200} // 类型为 const [int int]
const P5 {int a int b} {100, 200} // 类型为 const {int a int b}
const P6 (int a, int b, &int) { return a + b } // 相当于 def P6(int a b, &int) { return a + b }
const SZ 1024
const PI 3.1415926
romem P7 [int int] {100, 200}
immut P8 [int int] {xval, yval}

def #SZ 1024
def #PI 3.14159
def #2P 2*PI
def #PI f64 3.1415926
def #P7 pragma(runtime) [int int] {100, 200}
def #P8 pragma(runtime) [int int] {x, y}

pub #size 1024
pub #pi 3.14159
pub #2p 2*PI
pub #pi f64 3.1415926
pub #p7 pragma(runtime) [int int] {100, 200}
pub #p8 pragma(runtime) [int int] {x, y}

// 应该统一常量和变量，如果变量的值是编译时已知的，就自动解析为一个常量，只要不获取这个
// 变量的地址，这个变量就是一个常量，当然可能需要有一个不能修改的限定符。变量都是可以修
// 改的。仅存在于编译时的常量，和运行时可以访问的常量（保存在 rodata 分区的只读数据）。
// 例如常量数组，使用运行时变量索引进行访问 const A {1, 2, 3} def f(int i, &int) { return A[i] }
//
//  1.  仅存在于编译时的常量，没有存储位置，不是任何运行时数据，不会成为数据保存到 rodata
//      分区。编译时常量的存在，仅用于编译时计算，类似于 C 语言中的宏定义。
//          const TUPLE [int int] {32, 64}
//  2.  普通的只读常量，可以在运行时使用运行时才确定的参数对只读常量进行访问，可以对只读
//      常量进行取地址操作，除了不能写入外，可以像任何数据一样进行读取，该只读数据保存在
//      rodata 数据分区中
//          romem TUPLE [int int] {32, 64}
//  3.  初始化后不再修改的数据，即进入 main 函数后就不能在修改的只读数据，该数据可以放在
//      一个特殊的数据分区中，例如出厂设置分区，或者命名为 roinit 分区
//          immut TUPLE [int int] {int_variable, ver_number}
//  4.  进入 main 之后，运行时变量初始化后不再修改的数据，不进行归类，按第 5 类变量处理，
//      如果是一种方案，可声明为函数参数，因为函数参数在参数传递后总是不可修改的
//  5.  变量定义后一直可修改的数据
//          a := int undefined
//          a := int zeroed // 局部变量必须提供初始化，或显式指定 undefined
//          b := 0
//          a int undefined
//          a int zeroed
//          b 0
//  6.  未初始化的全局变量，即初始值为零的所有全局变量，都放到 bss 数据分区
//          def a := int 0 // 全局变量可以不提供初始化（提供 zeroed 或 0），表示未初始化全局变量
//          def a := float zeroed
//          def a := point zeroed
//          def a := float 0.0
//          def a := 0
//          def a int 0
//          def a point zeroed
//          def a 0.0
//  7.  有非零初始值的全局变量，都放到 data 数据分区
//          def a := 1024
//          def b := 3.14
//          def c := f64 3.14
//          def a 1024
//          def b 3.14
//          def c f64 3.14
//  8.  全局变量的前向声明 forward declaration
//          def a int extern
//          def b float extern
//  9.  线程局部变量和协程局部变量
//          def a "thread_local" := int zeroed
//          def b "thread_local" := float zeroed
//          def a "local" int zeroed
//          def b "local" float zeroed
//
// 定义的符号的前向声明方式，所有定义都是公开的，唯一不同是 pub 是公开导出的，但是外部
// 代码还是可以公开访问所有的代码。或者默认都是代码包私有的，声明成 pub 变成公开，但是
// 只是一种声明，外部还是可以 strict 关键字访问私有代码。所有定义都是公开，除非符号的
// 名称以 impl Impl IMPL impl_ Impl_ IMPL_ 和单下划线（_）开头，这些符号被认为是私有定
// 义。下划线开头的名称是编译保留的名称，有特殊含义，不能用作程序正常的符号名称。私有名
// 称都可以通过 __priv__.name 访问。名称的声明与定义的公开性是相互独立的，互不影响。
//
//  using int int // 别名和常量声明都是私有的
//  using reg reg
//  const PI int
//  romem RO int
//  immut IM int
//  def name int extern
//  def calc(int a, b, &int) extern // def 声明都是私有的
//  def main(int argc, **argv, &int) extern // main 函数默认是公开的，即使定义为 def 形式也是如此
//  def color enum
//  def color enum int
//  def color enum r32 [r08 lpri, rpri]
//  def point struct
//  def array $(anytype T, reg SIZE)
//  def transfer this
//
//  pub using int int
//  pub using reg reg
//  pub const PI int
//  pub romem RO int
//  pub immut IM int
//  pub name int
//  pub calc(int a, b, &int)
//  pub main(int argc, **argv, &int)
//  pub color enum
//  pub color enum int
//  pub color enum r32 [r08 lpri, rpri]
//  pub point struct
//  pub array $(anytype T, reg SIZE)
//  pub transfer this
//
// 保留限制区域的定义
//  strict region
//  use std_array std::array
//  let PI 3.1415926
//  final
//
//  pub global
//  use std_array std::array
//  let PI 3.1415926
//  final

// 定义函数和类型
// def name type_expr
def data $[fastcall align line] (int a) { return }
def calc $[fastcall align line] (int a, let b, &int) extern // 函数定义的声明
def calc $[fastcall align line] (int a, let b, &int) { return 0 } // 定义函数常量
def point $[packed] { float x float y float z } // 定义新的类型
def iovec $[unstable] { *byte data reg size }
def type { tie int i tie byte b tie char c tie float f off }
def array $(anytype T, reg SIZE) { [SIZE]T data reg size }
def transfer this { (*transfer self) close }
def color int {red, green = 1, blue} // 整数类型不是结构体，不能用大括号初始化，因此整数和大括号组合就是一个枚举类型
def color int {red, green = N+1, blue}
def chars $[strict] int {first = 'a', second = 'b', last = 'z'}
def mask int { red = 1 << *, green, blue } // # 表示默认值
def mask int { red = 1 << *, green, blue }
def oper int && r08 lpri r08 rpri { ADD = '+' {3, 2}, SUB = '-' {3, 2} }
def result byte { OK [string], ERROR [reg] }
def token byte { ATOM {byte id}, OPER {byte id}, TEST [int int], EXPR {int oper *expr lhs *expr rhs}, EOF}

// 字面量匿名类型
struct "unstable" { *byte data reg size }
struct "packed" { int a int [align 16] b float c float d }
struct (anytype T, reg SIZE) "packed" { [SIZE]T data reg size }
struct (int) "restrict" { red = 0, green = 1, blue = 2 }
struct (int {byte lpri byte rpri}) { add = '+' {3, 2}, sub = '-' {3, 2} }
int
*int
&int
@int
->int
=>int
-<int
>>int
!>int
[:]int
[string:]int
|flat_set|[:]int
|flat_map|[string:]int
[]int
[8]int
[~]int // 数组的长度由另一个变量决定
[#]int // reg size [~size]int data
[#|8]int // reg size [8]int data
[@]int // reg capacity reg size [~capacity]int data // 容量固定
[$]int // reg capacity reg start reg size [~capacity]int data
[int] // 单元素元组默认与其元素类型等价
[int $] // 但是这种写法与原类型不等价
[int [align 16]] // 错误，元组不能定制对齐，必须使用结构体定义
[int float point]
[int [(int a, int b) int] float]
array(int, 3)
point.struct
point
*point
&point
*&point
[]point
[(int a) int]
[(int a) int float "fastcall"]
[(int a, int b, *int [out] c)]
[(int a, int b) int int !failure !overflow]
[(int a, int b) int]
[(int a, int b) int int]
[(int a, int b) int [(int a, int b)] float]
[(int a, int b) int [(int a, int b) int] float]
[(int a, int b) [(int a) int]]
[(int a, int b) [(int a) "fastcall"]]
type [attrs] {name} (name type_list, type_list)
*int a // 类型转换
*int *byte a
*int *byte a.buffer
*int (*byte a).buffer // 不是单参数函数，因为函数了些必须包含在中括号内
*int (*byte a.buffer + size) // 包含操作符的一定时类型转换或表达式分组

// 定义命名类型
def type_name "unstable" { *byte data reg size }
def type_name { int a int b }
def type_name (anytype T, reg SIZE) { [SIZE]T data reg size }
def type_name (int) { red, blue, green }
def type_name int
def type_name *int
def type_name @int
def type_name []int
def type_name [8]int
def type_name point
def type_name *point
def type_name [int f32 point]
def type_name [int [(int a, int b) int] f32]
def type_name [(int a, int b) int]
def type_name [(int a, int b) int int "fastcall"]

def plarge_integer // 定义一个指针的新类型，可以放到该类型定义之前
    *large_integer

def point
{
    f32 x
    f32 y
}

def color (int)
{
    RED, GREEN, BLUE
}

// 定义常量，名称在类型之前定义类型，名称在类型之后定义常量或变量或值的类型转换

const calc [(int a, int b) int] { return a + b } // 错误，函数必须使用 fn 关键字定义
const name struct (int) "restrict" { RED, GREEN, BLUE } { .RED }
const data struct { int [align 16] a int b } { 1, 2 }
const size int_type 0
const size int_type.struct 0
const size color.struct { .RED }
const size int 1024
const size (a + b * c)
const data calc(1, 2)
const [mem] name 3.14 // 会保存仅内存中，运行时可寻址
const [run] name [int, int] {x, y} // 编译时未知，运行时初始化后不可变
const [mut] name 0 // 编译时变量，运行时常量

let (int)
{
    PI = 16,
    SIZE = 4096,
}

const main [(int argc, [][]byte argv) int "fastcall"] // 禁止
{
    return 0
}

fn main(int argc, [][]byte argv) int "fastcall" // 函数定义（一种常量）的简化写法
{
    return 0
}

// 局部变量定义

value = local struct "packed" { int a int b } { 1, 2 } // 局部变量
value = local *int (*byte p + size) // 类型转换
value = local int 1024
value = local float 3.14
value = local struct (int) { RED, GREEN, BLUE } { .RED }
value = local struct { int a int b } { 1, 2 }
value = local [(int a, int b) int] { return a + b }
value = local [(int a, int b) int "fastcall"] { return a + b }
value [align 16] = local int 1024, [align 32] data int undefined
value = local int undefined
value = local 0

let {
    value = int 1024,
    value = float 3.14,
}

let int {
    value = 1024,
    value = 4096,
}

def AccessMask (r32) "bits"
{
    file
    {
        file_read_data = 1,
        file_write_data = 2,
        file_append_data = 4,
    },
    dir
    {
        file_list_directory = 1,
        file_add_file = 2,
        file_add_subdirectory = 4,
    },
    standard
    {
        delete = 0x0001_0000,
        read_control = 0x0002_0000,
        write_dac = 0x0004_0000,
        write_owner = 0x0008_0000,
        synchronize = 0x0010_0000,
    },
}

masks = local AccessMask(file) { .file_read_data | .file_write_data }
masks = local AccessMask(file|standard) { .file_read_data | .read_control | .synchronize }

// 全局变量定义

size = static int 0
data = static struct "packed" { int a int b } { 1, 2 }

size = thread reg 1024
data = thread struct "packed" { int a int b } { 1, 2 }

data = static 0
data = static int 0
data = static struct "packed" { int a int b } { 1, 2 }

size = thread 0
size = thread reg 1024
data = thread struct "packed" { int a int b } { 1, 2 }

size = static int 1024
size = global int 1024
data = thread struct { int a int b } {1, 2}

static int { size = 1024 }
static { size = int 1024 }
static { data = 1024, size = 4096, }
static int { size = 0, data = 1024, }
thread int { data = 0, size = 1024, }

// 导入和别名

import <lang.code> // 导入标准头文件
import "lang.code" // 相对于当前目录
import "../lang.code" // 相对于当前目录
import path "lang.code" // 相对于 path 目录
import path "../lang.code" // 相对于 path 目录
import path "lang/math.code" // 相对于 path 目录

using lib import path "lang/math.code"
using lib import "lang.code" // 如果冲突可添加一个前缀名字空间 lib:name
using 3rd import "math.code" // 3rd:math

using int_type std.big_int // 引用外部类型不会定义一个本地类型名称，而 struct int_type == std.big_int 会定义一个本地类型名称
using int_data std.math.pi // 引用外部常量不会定义一个本地常量名称
using int_data lib.value // 引用外部变量不会定义一个本地变量名称
using math std.math // 引用外部名字空间
using name.* 3rd.lib.math.*

dt writer.struct
{
    reg capacity
    reg offset
    *byte buffer
}

dt writer.interface
{
    [(*writer, []byte data) reg] write
    [(*writer, *iodata data, @iovec pend)] writev
}

[dt writer] ``` // writer 必须是一个结构体名称，以单独成行的 ``` 结束，不是遇到 ``` 就结束

fn from(*byte buffer, reg capacity) writer.struct
{

}

fn from(*writer self) *writer.interface // 上一个 struct writer 的 interface
{

}

fn write(*writer self, []byte data) reg // *writer 表示同时传递 struct 和 interface，*writer.struct 表示只传递 struct
{

}

fn stride(*writer self, reg bytes) reg
{

}

fn recede(*writer self, reg bytes) reg
{

}

```

// 类型变量定义
def name (type) { ... } // 函数字面量
def name this { ... } // 接口
def name int && type name type name { ... } // 枚举
def name { ... } // 类型，大括号内类型名开头
def name [int] // 元组，相当于定义 int 类型的别名，但定义的是一个新类型
def name [*int] // 如果一个函数接收 *int 参数，不能直接将 name 类型变量传给该参数，必须显式指定字段
def name [[2]int]
def name [int float point]
def name [int a; int b] // 命名元组，相当于结构体
def name int
def name *int // 由于类型不能有间接性，不能定义指针的别名
def name float
def name [3]int
def name (int a, int b, &int) // 函数指针
def name $[distinct] int // 定义全新的类型，新类型与原来的类型字面量完全不同，不能传给类型字母量也不能将类型字母量传给新类型，必须使用强制类型转换或显式构造
def name $[distinct] *int // 由于类型不能有间接性，不能定义指针的别名
def name $[distinct] [2]int
def name $[distinct] (int a, int b, &int)
def name $[distinct] (int a, int b, &int) { ... } // 新类型不能直接传给函数类型字面量
def name $[distinct] { ... } // 新类型不能直接传给结构体类型字面量
def name $[distinct] int && type name type name { ... } // 新类型不能直接传给枚举类型字面量
def name $[distinct] [int]
def name $[distinct] [*int]
def name $[distinct] [[2]int]
def name $[distinct] [int float point]
def math std.math // 定义命名空间名称别名
def name.* 3rd.name.*
def name const_expression // 定义常量，其实就是在定义类型并赋予常量值
def name int { red, green } .red // 必须使用 def 定义
def name (int a, int b, &int) { ... } // 必须使用 def 定义
def name {int a int b} {1, 2}
def name int 3
def name float 3.14
def name [int] {1}
def name [int float] {3, 3.14}
def name a + b * c
def name $[rom] 3.14 // 会保存仅内存中，运行时可寻址
def name $[run] [int, int] {x, y} // 编译时未知，运行时初始化后不可变
def name $[mut] 0 // 编译时变量，运行时常量

let name $[align 16] = value // 定义变量
let name = int 3 // 类型转换
let name = float 3.14
let name = *int fer p // fetch reference
let name = der *int p // dereference

0aint 0areg 0afer 0ader 0ar08 0afloat 0abreak

(handle file_handle, buffer_size) // 函数调用，类型转换和变量定义不能区分，但可以通过前一个语义值是否是函数来区分
(handle file_handle, reg buffer_size) // 函数定义

// 定义别名
// using name name_expr
using mylib_array_push mylib_array.push
using mylib_array_* mylib_array.*
using func [fastcall aligas line] (int a, b, *int [out always] result, &int)
using type [int strict] { red, green = 1, blue }
using type [struct packed] [byte int byte float]
using type [struct packed] { int a, b, c float [alignas 16] d }
using int_array [16]int // 以别名方式定义新的类型
using tuple [int float string]
using func (int a, b, &int)
using int_type [.distinct] int
using int_ptr *int
using type [3]int // 默认有4个命名成员 xyzw 或 rgba
using type [int int int] // 默认有4个命名成员 xyzw 或 rgba
using type [3]float // 默认有4个命名成员 xyzw 或 rgba
using point [float float] // 默认有4个命名成员 xyzw 或 rgba

// 定义常量
// const name const_expr
const pi 3.1415926 // 编译时常量，运行时常量
const 2p 2 * pi // const float
const pi f64 3.1415926 // const f64
const pt point {100, 200} // const point
const p3 []int {100, 200} // const [2]int
const p4 [int int] {100, 200} // const [int int]
const p5 {int a int b} {100, 200} // const {int a int b}
const p6 (int a b, &int) { return 0 } // 相当于 def p6(int a, b, &int) { return 0 }
const imp_p7 1024 // 私有名称
const p8 [.run] [int int] {100, 200} // 编译时常量，运行时常量，且可在运行时访问（如获取地址，指为指针）
const p8 [.imm] [int int] {xval, yval} // 编译时未知，运行时在初始化之后不可改变
const data [.var] 0 // 编译时变量，运行时常量
const count [.redefinable] 0

const data = 3
const data += 4

// 定义全局变量
//  var name = value_expr
//  var name = type
//  var name = type value
var a = int // 未初始化全局变量，默认初始为零
var a = int 0
var a = int 10
var a = int zeroed
var a = point.init point.drop
var a = point {1, 2}
var [alignas 32] a = type value
var a = {int a, b float x float y} null
var imp_name = type vlaue // 私有名称
var imp_int_ptr = *int &a
var imp_point_ptr = *point &point
var imp_point point = {100, 200}
var data = {int a int b point point} {10, 20, {100, 200}}
var data = [int int point] {10, 20, {100, 200}}
var calc = (int a, int b, &int) null // 定义一个函数指针
var calc = (int a, b, &int) { return 0 } // 定义了一个函数指针，并赋了一个值

// 定义局部变量
//  let name value_expr
//  let name type
//  let name type = value
//  let name = value
//  let ..., name
//  let ..., name = value
let aaa = data {3, 4} // 注意类型名不能加上括号，例如 (Point)，因为它将变成一个函数类型
let ppb = *ppb ppb_alloc(alloc) // 快捷定义局部变量必须顶格写，*int的星号以及正负号之后不能有空白字符
let pos = dist + int scale_x(facter)
let len = int pos + &*byte p + size + f(g)
let len = int pos + fal *byte (p + size + f(g))
let pos = int dist + int scale_x(facter)
let len = int pos + fal *int *byte (p + size + f(g))
let [alignas line] tuple = read_tuple()
let a _ c = read_tuple()
let tuple (a b c) = read_tuple()
let len = typeof(pos) 3
let len = foo - 3 // 类型转换的一个问题是，遇到一元操作符的时候怎么办，这里默认进行减法运算
let len = int - 3 // 对于基本类型，int 肯定被识别为类型，因此这是一个类型转换
let len = foo (-3) // 这里明确表示是一个取负一元操作符，因此是一个类型转换，但也可能是一个函数调用，取决于 foo 是一个函数还是一个类型
let len = foo ~ -3
let len = struct foo -3
let len = struct foo ~ -3
let a b c = read_tuple()
let a b c = [3]int {1, 2, 3}
let a b c = [int float int] {1, 2, 3}
let p = *int undefined
let p = *int null, q = null // 同一类型可以使用逗号串连
let p = *int null, q = undefined // q 未初始化
let a = int undefined, b = undefined, c = undefined // 定义三个未初始化的int变量

// 定义局部变量，类型转换，考虑二元操作符当作一元操作符时的情况（- + * &），代码行不能
// 以小括号开始，否则报错。D 语言禁止大多数原始表达式语句，所以如果没有产生副作用，就
// 不允许这样编写；但在操作符重载的情况下，例如重载了乘法，foo * x 要区分是乘法还是一
// 个变量声明，在重载函数中可能会产生副作用。而 C# 就没有这么纠结这个问题，无论如何一
// 个二元运算表达式都不能单独形成独立的语句，遇到 foo * x 的情况，一定是一个变量声明。
//  1.  类型转换时，类型字面量不需要添加 'type 转换前缀
//  2.  named_type {initialize_list} 形式也不需要添加 'type 转换前缀
//  3.  named_type undefined 形式也不需要添加 'type 转换前缀
//  4.  符号 - 正号 + 可以正常使用，当出现分歧时，添加括号就行 (-3.14) (+10)
//  5.  取地址操作符 &(fetch reference) fer ref address-of of   取址 fetch address   fad fer fer fet
//  6.  解引用操作符 *drf) get value in reference inf           取值 fetch value     fal fel der det
//  let a = expr, b = expr, c = expr
//  let a, b, c = {expr, expr, expr} or get_tuple()
//  let a type = expr, b = expr, c = expr, ...
let a = a + int b + c * d               fet p <= a + b
let a = a + (int b + c) * d             det **int p <= curr + size
let a = a + det p + size
let a = a + det (p + size)
let a = a + det *int b + size
let a = a + det (*int b + size)
let a = a + det det **int base + size
let a = a + det det (**int base + size) // 因为括号内有操作符，与函数声明不冲突
let a = a + det det (**int base + size) // 因为括号内有操作符，与函数声明不冲突
let p *int = fet **int base + size
let p *int = fet (**int base + size)
let point point = {100, 200} // 第一个 point 是类型
let p *point = fad copyof(point)
let p *point = fad {0}
let p *int = null
let q *int = undefined
let p *int = null, q = undefined
let a int = 0
let b int = 0
let a int = 0, b = 0
let o point = undefined
let pos point = {1, 2}
let point point = undefined
let o point = {1, 2}
let p *ppb = malloc(size)
let p *int = undefined
let p *int = ?, q = ptr_int
let a point = {100, 200}
let a [_]int = {20, 30, 50}
let a [8]int = {1, 2, 3, 4}
let tup [i32 f64 r08] = {500, 6.4, 1} // tup(0) tup(1) tup(2)
let tup (a b c) [i32 f64 r08] = {500, 6.4, 1} // tup.a tup.b tup.c
let a, b, c [i32 f64 r08] = {500, 6.4, 1} // a b c
let a, b, c [int _] = {1, 2, 3} // 三个整型变量
let fp (int a b, &int) = &calc
let tup (a b c) = {500, 6.4, 1} // tup.a tup.b tup.c
let data (value error) = read_tuple() // 元组类型值的返回 data(0) data(1) data.value data.error
let a, _ = read_tuple() // 赋值右边必须是一个元组类型
let _, a, _, b = data // 赋值右边必须是一个元组类型
a, _, b = {500, 6.4, 1} // 使用已经定义的 a 和 b
a, _, b = get_tuple() // 使用已经定义的 a 和 b
let a, b, c = [i32 f64 r08] {500, 6.4, 1}
let tup = {500, 6.4, 1}
let tup = [i32 f64 r08] {500, 6.4, 1}
let integers = {1, 2, 3}
let colors = {"红", "黄", "绿"} // 相同类型是数组，不同类型是元组，但两者都可以通过下标来访问
let set = {:1 :2 :3 :4 :5 :6}
let map = {"a":1, "b":2, "c":3}
let array_ints = {{1,2}, {3,4}, {5,6}} // 数组
let array_ints = {{1,2}, {3,4,5}} // 元组
let mixed_array = {{1,2}, {"a", "b", "c"}} // 元组
let int_array = mixed_array[0] // 3rd2.0 以数字开头的标识符，访问元组成员可能与浮点冲突
let str_array = mixed_array[1]
let o = *^p
let p = &a
let o = point {1, 2}
let ppb = *ppb malloc(size)
let p = *int null
let q = *int undefined
let a = 0
let b = byte 0
let ptr = alloc(1024) or panic()
let data = data {this, a = 1, 2, b = 3} // 元组类型变量定义 data.a data.b data(2)
let data = data {this, a = 1, b = 2, 3} // 可以实现对元组的修改 data.a = 10  data.b = 20
let a = int 0
let b = float 3.1415926 // 非大括号或undefined形式的类型转换，类型前加转换前缀
let calc = (int a, int b, &int) { return a + b} // 类型字面量可以自动识别，不需要添加转换前缀
let a = point{100, 200}
let a *int = ? // 行以变量名称 + 类型，或变量名称 + 表达式，表示一个局部变量的定义
let b *int = undefined // vsym + 大括号/undefined 都是类型的初始化，不需要添加转换前缀
let point = {100, 200}
let b = 3.1415926 // 数据标签，定义一个数据标签，其值是当前代码处表达式的值
let ppb = *ppb malloc(size)

#SIZE 3.14 // 单下划线开头且全大写（对于可以大写的语言）的名称表示定义一个常量
#3_PI 3 * 3.14
#DATA [int float] {1024, 3.14} // 仅编译时访问
#DATA runtime [int float] {1024, 3.14} // 运行时可访问
#DATA runtime [int float] {a, b} // 进入 main 函数之后不可修改

data align(4) = *int undefined
size align(8) = int 1, ratio = float 2
(size error) = read_tuple()
data(size error) = read_tuple()

a[0], *b = read_tuple()
a += 2
let data + 2

let a = a + int b + c * d               fad p <= a + b
let a = a + (int b + c) * d             fad **int p <= curr + size
let a = a + fal p + size
let a = a + fal (p + size)
let a = a + fal *int b + size
let a = a + fal (*int b + size)
let a = a + fal fal **int base + size
let a = a + fal fal (**int base + size) // 因为括号内有操作符，与函数声明不冲突
let a = a + fal fal (**int base + size) // 因为括号内有操作符，与函数声明不冲突
let p = *int fal **int base + size
let p = *int fal (**int base + size)
let point = point {100, 200} // 第一个 point 是类型
let p = *point fad fetch address  fad copyof(point)
let p = *point fad {0}
let p = *int null
let q = *int undefined
let p = *int null, q = undefined
let a = int 0
let b = int 0
let a = int 0, b = 0
lat a = int 1, b = float 2
let o = point undefined
let pos = point {1, 2}
let point = point undefined
let o = point {1, 2}
let p = *ppb malloc(size)
let p = *int undefined
let p = *ppb undefined, q = ptr_int
let a = point {100, 200}
let a = [?]int {20, 30, 50}
let a = [8]int {1, 2, 3, 4}
let tup = [i32 f64 r08] {500, 6.4, 1} // tup(0) tup(1) tup(2)
let tup(a b c) = [i32 f64 r08] {500, 6.4, 1} // tup.a tup.b tup.c
let a b c = [i32 f64 r08] {500, 6.4, 1} // a b c
let a b c = [int _] {1, 2, 3} // 三个整型变量
let fp = (int a b, &int) calc
let tup(a b c) = {500, 6.4, 1} // tup.a tup.b tup.c
let data(value error) = read_tuple() // 元组类型值的返回 data(0) data(1) data.value data.error
let a _ = read_tuple() // 赋值右边必须是一个元组类型
let _ a _ b = data // 赋值右边必须是一个元组类型
a[0], *b = read_tuple() // 逗号分隔的形式一定是赋值，不是变量定义
let a b = {500, 6.4, 1} // 使用已经定义的 a 和 b
let a b = get_tuple() // 使用已经定义的 a 和 b
let a b c = [i32 f64 r08] {500, 6.4, 1}
let tup = {500, 6.4, 1}
let tup = [i32 f64 r08] {500, 6.4, 1}
let integers = {1, 2, 3}
let colors = {"红", "黄", "绿"} // 相同类型是数组，不同类型是元组，但两者都可以通过下标来访问
let set = {:1 :2 :3 :4 :5 :6}
let map = {"a":1, "b":2, "c":3}
let array_ints = {{1,2}, {3,4}, {5,6}} // 数组
let array_ints = {{1,2}, {3,4,5}} // 元组
let mixed_array = {{1,2}, {"a", "b", "c"}} // 元组
let int_array = mixed_array[0] // 3rd2.0 以数字开头的标识符，访问元组成员可能与浮点冲突
let str_array = mixed_array[1]
let o = fal p
let p = fad a
let o = point {1, 2}
let ppb = *ppb malloc(size)
let p = *int null
let q = *int undefined
let a = 0
let b = byte 0
let ptr = alloc(1024) or panic()
let data = data {this, a = 1, 2, b = 3} // 元组类型变量定义 data.a data.b data(2)
let data = data {this, a = 1, b = 2, 3} // 可以实现对元组的修改 data.a = 10  data.b = 20
let a = int 0
let b = float 3.1415926 // 非大括号或undefined形式的类型转换，类型前加转换前缀
let calc = (int a, int b, &int) { return a + b} // 类型字面量可以自动识别，不需要添加转换前缀
let a = point{100, 200}
let a = *int undefined // 行以变量名称 + 类型，或变量名称 + 表达式，表示一个局部变量的定义
let b = *int undefined // vsym + 大括号/undefined 都是类型的初始化，不需要添加转换前缀
let point = {100, 200}
let b = 3.1415926 // 数据标签，定义一个数据标签，其值是当前代码处表达式的值
let ppb = *ppb malloc(size)

for let i 0; i < 10; i += 1 { }
for $i = 0; i < 10; i += 1 { }
for $i [0 to 10) step 1 { }
for $i [0 to 10] step 2 { }
for $i (10 to 0] step 1 { }

// 表达式的隔断，表示一个表达式的开始 let
// 局部变量的简化定义语法，复杂表达式需要添加括号，避免与后面括号括起的条件冲突，误解析为函数调用
// 函数可以返回函数指针，模板类型，数组，元组，它们都是可调用对象，可以继续进行调用
// 表达式的小括号，必须包含至少一个操作符
// 函数调用的小括号，包含操作符时必须指定 << 用于获取函数参数值，或者包含分隔逗号
// 单独存在的表达式（左边没有赋值目标），必须使用 of a - b * c 的 of 语句
// a int 0, b float 1
// a 1, b 3, c float 3.14
// a + b // 相当于 a +b // 必须写成 a +b
// a - c // 相当于 a -c // 必须写成 a -c
// a *int null // 必须写成 a *int 不能写成 a * int
if $a (point {100, 200} + b) (expr) { stmt ... } // 表达式换行后不会继续，除非以操作符或开始小括号或中括号结束
if ($a point {100, 200} + global.b, expr) { stmt ... }
if ($a $_ $c read_tuple(l), expr) stmt ... fine
if ($u lexer_next_utf8(), u == '\'' || u == prh_char_invalid)
    return TOKERR
if ($c getarray(l)[0][1]!(a)!(a == c), c != '\'') // 函数必须后接()操作符，连续调用必须使用!()操作符
    return TOKERR
if ($c getarray(l)) { ... }
if ($func getarray, not func()) // 获取函数的地址和数组的地址，必须使用取地址操作符
    return TOKERR
l.c = lexer_next_char(l)
l.cvalue = u
return CHARLIT
l.parse = utf8_to_unicode(l.parse, fad $unicode);
return unicode;

// 使用符号#定义局部常量，常量的定义不占用函数栈空间，而 $a 实际分配函数栈空间
string_reserve[s, #SIZE 64]
for i = [0 to SIZE) {
    string_unchecked_push[s, value]
}

def calc(int a, b, &int int [x y]) {
    x = a + b
    y = a * b
}

def calc(int a, b, &int int [x y] or error) {
    if a == 0 return error_invalid
    x = a * b
    y = e_notzero
}

def read_username(&string or error) { // 返回值的大小为 sizeof read_username_result，比 string 类型长一个字节，调用者必须检查错误码
    let f open("username.txt") or return // 这里 or error 如果成立会直接返回 open 函数的错误码
    let s string {}
    f.read_to_string(&s) or return
    if s == "unknown" return error_not_found
    return s
}

let s = read_username() or abort(error)
let s = read_username() where [a] { trim(a) } or "unknown"
let s = read_username() where trim(_) or "unknown"
if s.error abort(s.error)

// Option<T> 仅表示 “有/没有”，不携带错误原因，Result<T, E> 表示 “成功/失败” 并附带错误信息
// 相比传统的空值检查，none 和 error 的统一处理方式让 “忘记检查空值” 直接编译报错，编译器强制要求处理 “空” 情况
// 指针/函数指针/字符串 none 的 niche 值为 null, bool 可以使用 0x02 表示 niche 值
// char 字符 UNICODE 标量的上限 0x10FFFF，有大量高位值可用作 niche
// float 可以使用 N/A 值，int/reg 则必须手动指定，或使用 nonzero int，nonfini int，nonnull<T>
def divide(float a, float b, &float or none) { // 空值，有值，返回值的大小为 sizeof float，调用者必须检查 none 值
    if b == 0 return none
    return a / b
}

let a = divide(a, b) or abort(e_divbyzero)
let a = divide(a, b) where [x] { x * 10 } or -1 // 如果有值则捕获其值并乘以10，否则得到-1
let a = divide(a, b) where it * 10 or -1
if a == none
    abort(e_divbyzero)
elif b == null
    print("null")
else
    print("a/b=%", a)
fine

def calc(*file? file, *expr expr, &int) { // 如果加上了 none 属性表示值可能为空，必须要进行 none 检查
}

// Optional Type 的两个好处：
//  1.  编译器保证调用者必须检查可能为 none 的值
//  2.  编译器保证条件分支中 none 值不会传递赋给不能为空的变量或参数，参数默认都是不能为 none 的，除非明确指定为 noneable
// Optional Type 的一个坏处是：
//  1.  让代码变量繁琐，但是这是一种可选择性的有目的性的繁琐
//  2.  因为你可以有目的的选择在关注的代码上选用 or none
// 关于空值：
//  1.  默认不能将 null 传递给指针，除非它被显式声明为 *type?
//  2.  默认不能将 0 传递给 @nonzero 整数型变量
//  3.  默认不能将全一的值传递给 @nonalls 整数型变量
//  4.  空值是一个特殊的值，不应该在整个程序中泛滥传播
//  5.  or none 必须可以应用到任何类型，用来全面消除空值的泛滥传播
//  6.  @nonzero @nonalls 可以修饰结构体成员，使用这些成员必须经过 none 检查和传递性验证
//  7.  a where [x] { print(x) } or print("none") 增加新的语法保证简洁性和提供更高的安全性，原来的非空值只能通过if语句保证
//      新的语句将非空焊死在局部变量 x 中，print 根本访问不到可能为空的 a，因为函数闭包只能访问显式写在捕获参数中的值
//  8.  let x = a where [x] { x * 2 } or none // 变量 x 也将变成可空的值
//  9.  let x = a where [x] { x * 2 } or return + b or return // 表达式中可以在遇到 none 的地方直接返回空值
//  10. print(a where [x] { x * 2 } or -1)
//      print(a where 2 * it + 1 or -1)
//      a where print(it) or print("none")
//      a where it * 2 or none
//      a where it * 2 or return + b or return

def sqrt(float x, y, &float or none) { // 调用者必须检查 none 值，不管通过 or 还是 if [a] none 等形式
    let a divide(x, y) or return + divide(3, x) or return // 这里 or 如果成立会直接返回 none
    return sqrt(x * a)
}

def test $(int size, point p) {
    [size]int a
}

def array $(anytype t, int size) static size > 0 {
    [size]t a
}

def color enum { // 默认是 byte 或 r16 或 r32 或 u64，根据最大值的大小而定
    RED GREEN BLUE
}

def color int {
    RED = 1
    GREEN
    BLUE
}

def oper r32 [r08 lpri ~ rpri] { // sum type
    ASS {'=', 200, 201}
    ADD {'+', 211, 210}
    SUB {'-', 211, 210}
    MUL {'*', 221, 220}
    DIV {'/', 221, 220}
    POW {'^', 230, 231}
    DOT {'.', 251, 250}
    END {0} // 默认值为零
}

def read_username_result enum {
    OK [string]
    ERR [unsigned]
}

def token enum { // sum type
    ATOM {byte id}
    OPER {byte id}
    TEST [int int]
    EOF
}

def color (r08 red green blue)
def color (int red = 1 green blue)

def oper (r32 {r08 lpri, rpri}
    ASS {'=', 200, 201}
    ADD {'+', 211, 210}
    SUB {'-', 211, 210}
    MUL {'*', 221, 220}
    DIV {'/', 221, 220}
    POW {'^', 230, 231}
    DOT {'.', 251, 250}
    END // 默认值为零
)

def read_username_result (r08 ++
    OK {string}
    ERR {reg}
)

def token (r08 ++
    ATOM {byte id}
    OPER {byte id}
    TEST [int int]
    EXPR {int op *expr lhs the rhs}
    EOF
)

let atom = token {.ATOM, 1}
let oper = token {.OPER, '+'}
let test = token {.TEST, 1, 2}
let test = token {.TEST, a = 1, b = 2}
let eof = token {.EOF}
def token atom = {.ATOM, 1}
def token oper = {.OPER, '+'}
def token test = {.TEST, 1, 2}
def token test = {.TEST, a = 1, b = 2}
def token eof = {.EOF}

// 泛型代码相当于在目标文件中不能生成具体代码，而是生成一个代码模板
def expr byte { // 相当于是一种泛型类型
    VALUE {int n} // 相当于存储 {byte 0 int n}
    IDENT {int id} // 相当于存储 {byte 1 int n}
    TEST [int int]
    EXPR {int op *expr lhs *expr rhs} // 相当于存储 {byte 2 int op reg lhs rhs}
}

if [expr] == .VALUE { // 必须穷尽所有情况，否则编译报错
    ret = expr.n
} lf == .IDENT {
    ret = expr.id
} lf == .TEST(a b) { // 捕获元组的内容
    ret = a + b
} lf == .EXPR {
    ret = expr.op
}

if [expr] == .value
    ret = expr.n
lf == .ident
    ret = expr.id
lf == .expr
    ret = expr.op
lf else
    return error
ff

if expr == .IDENT {
    print("IDNET expr: %", expr.id)
}

if expr == .TEST {
    print("TEST expr: % %", expr.0, expr.1)
}

if expr == .TEST(_ a) { // 捕获元组的内容
    print("TEST expr: % %", expr.0, a)
}

if expr == .TEST(a b) {
    expr.a = 1
    print("TEST expr: % %", a, b)
}

def eat(*lexer lexer, token token) {
    return lexer.pop()
}

def peek(*lexer lexer, token token) {
    return lexer.top()
}

def eval(oper o, expr l, expr r, &expr) {
    var expr ? // var expr expr ? // let expr ? expr
    if [o] == '=' == '?'
        expr = .value(r.value.n)
        get_symbol(l.ident.id).value = r.value.n
    lf == '+' == '加'
        expr = .value(l.value.n + r.value.n)
    lf == '-' == '减'
        expr = .value(l.value.n - r.value.n)
    lf == '*'
        expr = .value(l.value.n * r.value.n)
    lf == '/'
        expr = .value(l.value.n / r.value.n)
    lf == '^'
        expr = .value(pow(l.value.n, r.value.n))
    lf else
        panic("bad operator %c", o)
    ff
    return expr
}

def eat(*lexer lexer, &token) {
    return lexer.pop()
}

def parse_expression(*lexer, int min_prior, &expr) {
    let lhs expr undefined
    if [lexer.eat()] .atom(it) {
        if (it == '0'..'9')
            lhs = .value(it - '0')
        elif (it == 'a'..'z' || it == 'A'..'Z')
            lhs = .value(get_symbol(it).value)
        else
            panic("bad token %d", it)
        final
    } elif .oper('(') {
        lhs = eval(parse_expression(lexer, 0)
        assert_eq(lexer.skip(), Token.oper(')'))
    } else {
        panic("bad token %d", it)
    }
    for {
        def expr = undefined
        if [lexer.peek()] == eof == oper(')')
            break
        if == oper(it) then
            expr = .expr(it)
        if == else then
            panic("bad token %d", it)
        lexer.skip()
        let prior Oper(expr.expr.op)
        if prior.lpri < min_prior
            break
        rhs parse_expression(lexer, prior.rpri)
        lhs = eval(expr.expr.op, lhs, rhs)
    }
    return lhs
}

def eat(*lexer lexer, &token) {
    return lexer.pop()
}

def parse_expression(*lexer, int min_prior, &expr) {
    def expr = undefined
}

// 因为函数的第一个参数可以重载，因此 tcp_poll(file, sock, wait) 和 file.tcp_poll(sock, wait) 都同样有效
def tcp_poll(*file, *socket, *poll_table, &poll) [m] "alignas 16" {
    def poll = undefined
    def *socket alignas(CACHE_LINE_SIZE) = socket
    let a = byte undefined
    let b = int undefined

    sock_poll_wait(file, sock, wait)

    state = inet_sk_state_load(sk)
    if state == TCP_LISTEN return inet_csk_listen_poll(sk)

    mask = 0

    shutdown = READ_ONCE(sk.sk_shutdown)
    if shutdown == SHUTDOWN_MASK || state == TCP_CLOSE then
        mask != EPOLLHUP
    if shutdown & RCV_SHUTDOWN then
        mask |= EPOLLIN | EPOLLRDNORM | EPOLLRDHUP

    if state != TCP_SYN_SENT && (state != TCP_SYN_RECV || rcu_access_pointer(tp.fastopen_rsk)) {
        target int sock_rcvlowat(sk, 0, INT_MAX)
        urg_data r16 READ_ONCE(tp.urg_data)
    }

    smp_rmb()
    if READ_ONCE(sk.sk_err) || !skb_queue_empty_lockless(&sk.sk_error_queue) then
        mask |= EPOLLERR

    return mask
}

def tcp_poll [[fastcall align 16]] (*file, *socket, *poll_table, &poll) [m] {
    let poll !poll undefined
    let "alignas line" sk socket
    let a byte undefined
    let b int undefined

    sock_poll_wait(file, sock, wait)

    let state inet_sk_state_load(sk)
    if (state == TCP_LISTEN) return inet_csk_listen_poll(sk)

    let mask 0

    let shutdown READ_ONCE(sk.sk_shutdown)
    if (shutdown == SHUTDOWN_MASK || state == TCP_CLOSE)
        mask != EPOLLHUP
    lf (condition)
        mask |= EPOLLHUP
    lf else
        mask |= EPOLLHUP
    ff

    if (shutdown == SHUTDOWN_MASK || state == TCP_CLOSE)
    {
        mask != EPOLLHUP
    }
    else if (condition)
    {
        mask |= EPOLLHUP
    }
    else
    {
        mask |= EPOLLHUP
    }

    if (shutdown & RCV_SHUTDOWN)
        mask |= EPOLLIN | EPOLLRDNORM | EPOLLRDHUP
    ff

    if (state != TCP_SYN_SENT && (state != TCP_SYN_RECV || rcu_access_pointer(tp.fastopen_rsk)))
        target = int sock_rcvlowat(sk, 0, INT_MAX)
        urg_data = r16 READ_ONCE(tp.urg_data)
    ff

    smp_rmb()
    if (READ_ONCE(sk.sk_err) || !skb_queue_empty_lockless(&sk.sk_error_queue))
        mask |= EPOLLERR
    ff

    return mask
}

// a * b + c / 3
// =>   Token.atom('a')
//      Token.op('*')
//      Token.atom('b')
//      Token.op('+')
//      Token.atom('c')
//      Token.op('/')
//      Token.atom('3')
//      Token.eof()
// =>   Expr.operation('+', ->) {
//          Expr.operation('*', ->) {
//              Expr.atom('a'),
//              Expr.atom('b'),
//          },
//          Expr.operation('/', ->) {
//              Expr.atom('c'),
//              Expr.atom('3'),
//          }
//      }

def perform_tcpa_open_accept(*TcpSocket tcp, r32 txbuf_size, r32 rxbuf_size) {
    let pdata = *TcpAccept cono_malloc_pdata(TCPA_OPEN_ACCEPT, TCPQ_UPPER, true, sizeof(TcpAccept))
    pdata.rxbuf_size = rxbuf_size
    pdata.txbuf_size = txbuf_size
    cono_freely_post(tcp.tcp_coro, pdata)
}

def report_tcpe_opened(*TcpSocket tcp) {
    let pdata = *TcpOpened tcpa_post_pdata(tcp, TCPE_OPNED, sizeof(TcpOpened))
    let txbuf = *ByteArrfit &tcp.txbuf
    pdata.tcp = tcp
    pdata.txbuf = arrfit_begin(txbuf)
    pdata.size = txbuf.size
    cono_freely_post(tcp.upp_coro, &pdata->head)
}

def epoll_proc(*coro) {
    epoll *epoll cono_data(coro)
    pdata *coro_pdata undefined
    action byte undefined
    point {100, 200}
    for {
        pdata = cono_pwait(coro)
        action = pdata.action
        if action == COAC_EXIT // 省略大括号，读取一条语句
            break
        if [action] EPAC_DEL_CLOSE
            epac_del_close(epoll, (int)pdata.u.value)
        elif EPAC_POLL_ONCE
            epac_wait(epoll)
        elif EPAC_POLL_ALL
            for epac_wait(epoll) void
        else
            debug prerr(action)
    }
}

def main(void) {
    print("hello")
}

def main(int argc, **byte argv, &int) { // main 函数默认是 public
    print("hello world\n")
    return 0
}

def main(&int) [m] {
    print("hello world\n")
    return 0
}

def main(int argc **byte argv >> int)
def scale(type point int a b)
def calc(int a b >> int)
Array $T $int size { [size]T a }
Color $i08 [[strict]] {RED = 1, BLUE = 2, YELLOW = 3}
BitValue $int {FLAG_BIT1 = 1 << enum, FLAG_BIT2, FLAG_BIT3, FLAG_BIT4}

TcpAction $i08 {
    TCPA_OPEN_ACCEPT
    TCPA_TX_DATA
    TCPA_RX_DONE
    TCPA_CLOSE_REQ
    TCPA_CLOSE_CFM
    TCPA_EPOLL_IND
}

TcpAccept {
    ConoPdata head
    r32 rxbuf_size
    r32 txbuf_size
}

perform_tcpa_open_accept(*TcpSocket tcp r32 txbuf_size r32 rxbuf_size) {
    pdata cono_malloc_pdata(TCPA_OPEN_ACCEPT, TCPQ_UPPER, true, sizeof(TcpAccept))
    pdata.rxbuf_size = rxbuf_size
    pdata.txbuf_size = txbuf_size
    cono_freely_post(tcp.tcp_coro, pdata)
}

report_tcpe_opened(*TcpSocket tcp) {
    txbuf fad tcp.txbuf
    pdata tcpa_post_pdata(tcp, TCPE_OPNED, sizeof(TcpOpened))
    pdata.tcp = tcp
    pdata.txbuf = arrfit_begin(txbuf)
    pdata.size = txbuf.size
    cono_post(&pdata->head)
}

epoll_proc(*Cono cono) {
    epoll cono_data(cono)
    pdata fal ConoPdata undefined
    action byte undefined
    for {
        pdata = cono_pwait(cono)
        action = pdata.action
        if action == COAC_EXIT
            break
        if [action] EPAC_DEL_CLOSE
            epac_del_close(epoll, (int)pdata.u.value)
        elif EPAC_POLL_ONCE
            epac_wait(epoll)
        elif EPAC_POLL_ALL
            for epac_wait(epoll) void
        else
            debug(prerr(action))
        endf
    }
}

// 结构体参数是该结构体定义的所有变量都共享的参数，即静态数据
Writer [[comptime]] $T // 可以有两种实现，一种时编译时实现速度快但代码大，一种时运行时实现速度慢一点但代码小
    $(*T p int c) put
    $(*T p Ptr p int n int) write
{}

// File类型的静态数据布局：
// File.Writer  put(File* self int c)
//              write(File* self Ptr p int n int)
// File.Reader  get(File* self)
//              read(File* self Ptr p int n int)
File {
    Ptr fd
    @impl Writer(File, file_put, file_write)
    @impl Reader(File, file_get, file_read)
}
generic_write(*Writer writer) { // 实际上参数会传递 file 以及 File.Writer 静态数据的地址
    func writer.write
    func(writer)
} // 如果是编译时实现，对每个实现类，都会生成一个特定的 genric_write 函数，其中的 func 会直接替换为实际函数，这种泛型实现是一种非常灵活的填鸭式的代码实现

Calc(int a b int)

def snode $T {
    this next
    T data
}

for $i I 0 .. 9 {
    i int *ref *I addr
    pos + *ref &*I (*byte p + size + f(g))
}

def memcpy(reg dest unsigned src int count)
def memcpy(reg dest unsigned src int count) 'intrinsic'
def memcmp(reg dest unsigned src int count return int) 'intrinsic'
def memset(reg dest byte value int count return) 'intrinsic'
def lock_cmpxchg(*T p T old T new return T) 'intrinsic'
def coroguard(*coro p return coro_guard) 'cdcel inline'

Calc (int a b int)
Snode $T { this next T data }
for [&] i I 0 .. 9 {
    i int fal *I addr
    if i%2 continue &
    pos + fal &I (*byte p + size + f(g))
}
memcpy (Ptr dst src int count)
memcmp (Ptr dst src int count int)
lock (*T p T old new T)
coro_guard (*Coro coro CoroGuard)
get_coro_guard(def *coro coro def ptr)

// 类型并不需要提前声明，因为可以通过词法直接分辨，函数类型如果可以通过传递的参数匹配也无需提前声明
extern T1
extern T2
extern T3
extern T4
extern T5
extern T6
extern T7
extern Calc
extern MyInt
extern Coro

// 定义变量，包括函数变量，一个非类型标识符后跟一个类型表示定义该类型的一个变量
CoroProc (*Coro coro)
print $string fmt ($T ... int)
print (string fmt $T ... int)
print"width % height %\n"(width, height)
print("width % height %\n", width, height)

calc $int a b (int c d int)
calc"2,3"(c, d)

def print(reflex $a string fmt) {
}

def reader $p {
    (*p int size return int) read
    (*p return int) get
}

def push(trait reader) {
}

pub main(&int) {
    return 0
}

pub main(int argc, **char argv, &int) {
    return 0
}

pub calc(int a b) int {
    return a + b
}

def scale(type point, float factor) {
    point.x *= factor
    point.y *= factor
}

def scale(type point, float factor) "cdecl align 64" {
    p.x *= factor
    p.y *= factor
}

def scale(type point, float factor) "fastcall" {
    p.x *= factor
    p.y *= factor
}

def next(*node!(T)) *T {
    return node.next
}

def size(*triple(int size, $t, $u)) int {
    return triple.a + size + sizeof(t)
}

data { int a b } {1, 2}
data *{ int a b } &{1, 2}
data [2]{ int a b } {{1, 2}, {3, 4}}
data Data {1, 2}
data *Data &data
data Data[2] {data1, data2}

found .. index array_find(<<array, item)
found .. error array_find(<<array, item)

cal2 (int a b int) { return a + b }
cal2 (int a b int) { return a + b } (1, 2)
cal2 *(int a b int) (int a b int) {return a + b } // 函数不需要声明成指针，因为它本身就是指针
cal2 *(int a b int) Calc {return a + b }
cal2 [2](int a b int) {Calc {return a + b}, Calc { return a * b }}
cal2 Calc { return a + b }
cal2 *(int a b int) &{return a + b }
cal2 [2](int a b int) {Calc {return a + b}, Calc { return a * b }}
cal2 *Calc &(int a b int) {return a + b }
cal2 *Calc &{return a + b }
cal2 Calc{return a + b}
cal2 [2]Calc {Calc {return a + b}, Calc { return a * b }}
cal2 [2]Calc {Calc {return a + b}, Calc { return a * b }}

let a = undefined // 错误，undefined 必须明确指定类型
let a = 42
let a = +99
let a = -1
let a = 'a'
let a = \t
let a = \0
let a = \9
let a = \x00
let a = \xff
let a = \{0000}
let a = \{ffff_ffff}
let a = 3.14
let a = "hello"

let a + 1
let a * b

// "def" type_symb "=" expr {, symb "=" expr}
def *ppb = malloc(size) // 全局类型和变量只能使用 def 和 pub 关键字定义
def *int p = null, q = undefined
def point = undefined, o = {1, 2}
def int a = 0, b = 0
pub *ppb = malloc(size)
pub *int p = null, q = undefined
pub point = undefined, o = {1, 2}
pub int a = 0, b = 0

// "let" type_symb|symb "=" expr {, symb "=" expr}
let *ppb = malloc(size) // 局部变量只能使用 let 关键字定义，等号左边只能定义一个变量
let *int p = null, q = undefined
let int a = 0, b = 0
let point o = undefined, pos = {1, 2} // 自定义类型变量要么使用该形式，要么使用下一种形式，其他形式都禁止
let point = undefined, o = {1, 2} // 类型名与变量名同名的形式
let point = point undefined, o = point {1, 2} // 冗余，不允许
let point point = undefined, o = {1, 2} // 冗余，不允许
let type point = undefined, o = {1, 2} // 冗余，不允许
let ppb = *ppb malloc(size)
let p = *int null, q = *int undefined
let a = 0, b = byte 0
let ptr = alloc(1024) or panic()
let data = data {this, a = 1, 2, b = 3} // 元组类型变量定义 data.a data.b data[2]
let data = read_tuple(''_, a) // 元组类型值的返回 data[1] data.a
let integers = {1, 2, 3}, colors = {"红", "黄", "绿"}
let array_ints = {{1,2}, {3,4,5}}
let mixed_array = {{1,2}, {"a", "b", "c"}}
let int_array = mixed_array[0] // 3rd2.0 以数字开头的标识符，访问元组成员可能与浮点冲突
let str_array = mixed_array[1]
let a = int 0, b = float 3.1415926 // 非大括号或undefined形式的类型转换，类型前加转换前缀
let calc = (int a b return int) { return a + b} // 类型字面量可以自动识别，不需要添加转换前缀
let a = point{100, 200}, b = *int undefined // vsym + 大括号/undefined 都是类型的初始化，不需要添加转换前缀
let a = int{0}, b = float{3.1415926}
let a = 't' // 字符 t
let a = t {a + b} // 类型转换成类型 t
let a = '' // 空字符，非法
let a = ''abcd'' // 将多字符当作整数使用，合法

dat2 Data {3, 4}
data (r32 bool) parse_hex_number(slice(hex, it*2, 2))
data.r32
data.bool
data {r32 a bool b} parse_hex_number(slice(hex, it*2, 2))
data.a
data.b
data parse_hex_number(slice(hex, it*2, 2))
data.0
data.1

let (int a b int) cal2 { return a + b }
let (int a b int) cal2 { return a + b }
let Calc cal2 { return a + b }
let Calc cal2 calc
let cal2 calc

dat3 *{ int a b } &{3, 4}
dat3 [2]{ int a b } {{3, 4}, data}
dat3 *{ int a b } &{3, 4}
dat3 *Data &data
dat3 [2]Data {{3, 4}, data}

cal3 *(int a b int) &{ return a + b }
cal3 *(int a b int) &calc
cal3 (int a b int) { return a + b }
cal3 Calc { return a + b }
let cal3 calc

// 基本类型和指针不通过大括号进行初始化而是直接给值，根据语法定义一个变量的同时必须进行初始化
// 一个非类型标识符后跟一个类型表示定义该类型的一个变量
// 一个非类型标识符后跟一个非类型标识符，表示用后面的非类型标识符的值定义一个变量
// 一个非类型标识符后跟一个字面常量，表示用字面常量定义一个变量

cal3 *(int a b int) null
cal3 *(int a b int) &{ a + b }
cal3 *(int a b int) calc

numb errno null
numb float 3.14
numb *int null
numb *int &data
numb bool false

let data false
let data "Hello World"
let data 3.14
let data 1024 // 可以使用字面量直接赋值
let data calc // 但如果是变量值，没有类型转换的情况下必须使用大括号赋值

calc Calc { a + b }
data Data {1, 2}
data int 1024
numb errno null
numb float 3.14
numb *int &data
calc Calc { a + b }
data Data {1, 2}
data int 1024
numb errno null
numb float 3.14
numb *int &data
temp int 1024
temp float 3.14

temp int calc(1, 2)
temp Calc { a + b } (1, 2)
temp Calc { a + b } (1, 2)
temp (int a b int) { a + b } (1, 2)

// 同一行连续的语句必须使用逗号分隔
i = int 0, sume = 0
bytes = {more}, same_as_prev = {userdata_bytes != 0}

for i int 3 .. 10 { /* */ }

// ~ 之前必须是结束大括号，也即嵌套的上层 for 必须加大括号，不能是 for then for {} ~ if ()
// 也即 for 必须加大括号，如上面 ~ if 不知道是第一个 for 还是第二个 for 的后置条件
for {
    capacity *= 2
} ~ continue if (capacity < new_capacity)

// 函数和普通变量提前声明，同一个变量声明可以出现多次，定义一个变量时必须有初始化也即
// 推荐仅在使用的地方才进行变量定义不提前定义变量
// 类型不需要提前声明，因为其名称可以由词法分辨
extern calc (int a b int)
extern scale (Point p float factor)
extern data { int a b }
extern calc Calc
extern data Data
extern data int
extern numb errno
extern numb float
extern numb *int

static if expr {
    calc Calc null
} else {
    extern calc Calc
}

static if expr { calc Calc null } else { extern calc Calc }

static assert(SIZE >= 1024)
assert(sizeof(int) == sizeof(reg))
real_assert(sizeof(*p) == sizeof(point))

// https://squidfunk.github.io/mkdocs-material/reference/admonitions/
// https://github.com/cloudwu/datalist
// https://toml.io/cn/v1.0.0

[user]
name "fido"
member_since Date`{1999-08-04}
age 23

Fruit {
    string name
    []int rates
    { string color shape { int hight width { string a b } desc string info } size } physical
    { string name int id }[@arrfit] varieties
    { bool sweet } taste @optional
    { bool smooth } texture
}

Fruit {
    string name
    []int rates
    struct {
        string color shape;
        struct {
            int height width;
            struct {
                string a b;
            } desc;
            string info;
            string desc;
        } size;
    } physical;
    { string name; int id } [@arrlit] varieties
    { bool sweet } taste @optional
    { bool smooth } texture
}

[apple] fruit // 以另一个[var Type]结束，明确是字面常量赋值不需要使用=等号，否则需要使用调用语法进行初始化
physical color "红" size height 23 width 24 desc a "a" b "b" ||| size info "i"
physical shape "round"
taste sweet true
texture smooth true
rates [80, 75, 95]

[apple] fruit // 定义 apple
physical color "红" size height 23 width 24 desc a "a" b "b"
physical size info "i" desc "d"
physical shape "round"
taste sweet true
texture smooth true

[apple.physical] // 给 apple.physical 赋值
color "黄"
size height 23 width 24
shape "round"
sweet true
smooth true

[apple] fruit // 使用顶格和 ||| 控制缩进，0~3个空格是顶格字段，>=4个空格或>=1个Tab才是子字段
physical
    color "红"
    size
        height 23
        width 24
        desc
            a "a"
            b "b" void
    size
        info "i"
        desc "d"
physical
    shape "round"
taste
    sweet true
texture
    smooth true

[apple] fruit
physical color "红"
    size height 23 width 24 desc a "a" b "b" |||
    size info "i" desc "d"
physical
    shape "round"
taste sweet true
texture smooth true

[apple] fruit
physical color "红"
    size
        height 23
        width 24
        desc a "a" b "b" |||
    size
        info "i"
        desc "d"
physical
    shape "round"
taste
    sweet true
texture
    smooth true
void

[apple] fruit
physical
    color "红"
    size height 23 width 24
    desc a "a" b "b"
physical
    size info "i"
physical
    shape "round"
taste
    sweet true
texture
    smooth true

[apple] fruit
physical
    shape "round"
    color "红"
    size info "i"
    height 23 width 24
    desc a "a" b "b"
taste
    sweet true
texture
    smooth true

[global]
a true
b 1024
s "hello"

[apple] fruit
fruit_type name "pug"

[fruits] []fruit
name "apple"
physical color "red" shape "round"

[fruits] []fruit
varieties
    name "red delicious"
    id 1
name "banana"
varieties
    name "granny smith"
    id 2
varieties
    name "plantain"
    id 3

[fruits] []fruit
name "banana"
void

import "src/lang/math" // 加载静态代码
time:Time
math:*

优先级（从高到低） ::

    12 从左到右    a:b 名字空间由代码包和文件内代码分块表示，代码分块的表示形如 :::time::: 代码包由一个文件夹组成
    11 从左到右    a() a[] a.b a->b 函数调用，数组下标，成员访问
    10 从右到左    -a +a ^a !a type a &a fal a sizeof a typeof a ->> <<-  not neg int &fal *int [2]int
     9 从左到右    a.&b a->&b 返回成员地址，相当于(&)a.b
     8 从左到右    a*b a/b a%b a&b a<<b a>>b a<<<b a>>>b  mul_op   --> <-- &^
     7 从左到右    a+b a-b a|b a^b             add_op   |^
     6 从左到右    a<b a>b a<=b a>=b           rel_op
     5 从左到右    a==b a!=b
     4 从左到右    a&&b
     3 从左到右    a||b
     2 从左到右    a?:b  ?<  ?=  ?>
     1 从右到左    a=b a+=b a-=b a*=b a/=b a%=b a<<=b a>>=b a<<<=b a>>>=b a&=b a^=b a|=b
     0 从左到右    a,b

    -- ++ .. ** %% ?? :: ==
    ... --*-- --.-- ## @@ $$

    为什么没有 ++ 或 -- 运算符。前置递增和后置递增，以及它们的递减等价物，看起来简单但
    实际上很复杂。它们需要了解求值顺序，并会导致微妙的错误。f(i++) 或 a[++i] = b[i] 都
    令人困惑，即使规则定义得很清楚。移除这是一个重大的简化。x += 1 稍微长一点，但它是明
    确的。

    交换操作
        a <=> b
    以下两种形式的变量初始化，symb 一定是一个类型名称：
        symb { initializer }
        symb undefined

     逻辑操作符 || && 混用时，强制要求添加括号；
     所有的赋值语句如果不是单独成一个语句，而是出现在语句中，强制要求添加括号；

为了省略大部分的分号并避免歧义，一元操作符使用特殊的语法形式： ::

    小括号包含类型用来定义类型或用作类型转换操作符，小括号包含值表示表达式的一部分。
    大括号只能包含值或由值组成的语句列表，值由变量常量操作符组成。
    取地址 & 改为 (&) 地址标记 &1 &2 fer fad (fetch address)
    解引用 * 改为 (*) (**) (*&) (**&) 地址引用 *&1 *&2 fal fal (fetch value)

    @negt()     @-          @-3.14      @-c         (-3.14) (-c)
    @posi()     @+          @+6.24      @+c         (+6.24) (+c)
    @comp()     @^          @^1024      @^c         (^1024) (^c)
    @fer()     (&)         @&data                  (&)data (*&)data    &data    fal &data
    @der()     (*)         @*p         @**pptr     (*)p    (**&)ptr calc(-3.14, +6.28, ^c, &data, *p, **&ptr) 前面必须有分隔符，包括左括号（( [ {），逗号（,），或（@）

// 条件语句包含传统C的if和switch：
//  if cond { expr }
//  if cond return expr
//  if cond { expr } else if_stm
//  static if cond { expr } else { expr }
//  static if cond { expr } else if cond { expr }
//
// 逗号操作符，一路否定、两路、三路操作符
//  let {expr, expr, epxr}
//  expr or expr
//
//  let [boolexpr] statement else statement
//  let [a] let [b] stmt else stmt else stmt
//  let [a] stmt else let [b] stmt else stmt
//
//  let [a <> b] ?< statement ?= statement ?> statement
//  let [a] ?< stmt ?= stmt ?> stmt
//  let [a] ?< let [b] ?< stmt ?= stmt ?> stmt ?= stmt ?> stmt
//  let [a] ?< stmt ?= let [b] ?< stmt ?= stmt ?> stmt ?> stmt
//
//  0. 以下then是以下关键字之一：
//      goto
//      break
//      final
//      continue
//      return
//      yield
//
//  在 then 所代表的语法位置，只能出现上面的关键字，或者
//      在同一行的单条语句
//      开始大括号 {
//      一个物理换行 <\n>
//      任意个数标签标识符的定义
//
//  1.  一般条件语句
//  if expr { stmt }
//  if expr { stmt } else { stmt }
//  if expr { stmt } else if expr { stmt } else { stmt }
//
//  2.  简单条件语句 (不对：endif 语句还可以是 else elif 或者 return break continue goto 等跳转语句)
//  if (expr) stmt final
//  if (expr) stmt else stmt final
//  if (expr) stmt elif (expr) stmt else stmt final // 必须是 elif 否则 endf 不知道是终结 if 还是 else if 中的 if
//
//  if (a <= 0xc1) print(a) let n = 1 return 0
//
//  注意 else if 之间不能插入跳转标签，但可以调整写法实现相同的目的：
//      if (expr) {                 if (expr) {
//      } else if (expr) {          } else {
//      } else {                    label: if (expr) {
//      }                               } else {
//                                      }
//                                  }
//  if (expr)
//      stmt
//      if (expr)
//          stmt
//      final
//  elif
//      stmt
//      if (expr)
//          stmt
//      elif (expr)
//          stmt
//      final
//  final
//
//  if (a == 1) print(a) elif print(b) final
//  if (a == 1) print(a) elif (a == 2) print(b) final
//  if (a == 1) print(a) elif (a == 2) print(b) else print(c) final
//
//  if (expr) statement final
//  if (expr) statement else statement final
//  if (expr) statement
//  elif (expr) statement
//  else statement
//  final
//
//  if (expr) statement final
//  if (expr) statement else statement final
//  if (expr) statement
//  elif (expr) statement
//  else statement
//  final
//
//  if (curr_time < start_time) then return curr_time // then 后只能是一条终止语句（return/break/continue/goto），且只能配合if使用，且表示if语句的结束
//  if (curr_time < start_time) // 还是不支持这种 then 形式的语句，因为很容易混淆
//      then return curr_time
//
//  if (curr_time < start_time) start_time = curr_time final
//  if (curr_time < start_time)
//      start_time = curr_time final
//  if (curr_time < start_time)
//      start_time = curr_time
//  final
//
//  if (curr_time < start_time) return final
//  if (curr_time < start_time)
//      return final
//  if (curr_time < start_time)
//      return
//  final
//
//  if (curr_time < start_time)
//      return curr_time final
//  if (curr_time < start_time)
//      return curr_time
//  final
//
//  if (curr_time < start_time)
//      start_time = curr_time
//      return curr_time final
//
//  if (curr_time < start_time)
//      start_time = curr_time
//      return curr_time
//  final
//
//  if (curr_time < start_time)
//      start_time = curr_time
//  elif (curr_time > end_time)
//      end_time = curr_time
//  final
//
//  if (expr) stmt final // 必须是 elif 否则 endf 不知道是终结 if 还是 else if 中的 if
//  if (expr) stmt else stmt final // 必须换 else，因为分不清 else if 是 elif 的误写，还是 else { if () ... } 逻辑
//  if (expr) stmt elif (expr) stmt else stmt final
//  if (expr)
//      stmt
//  elif (expr)
//      stmt
//  else
//      stmt
//  final
//
//  if (expr)           if (expr) {                 #if expr
//      stmt                stmt                        stmt
//      stmt                stmt                        stmt
//  elif (expr)         } elif (expr) {             #elif expr
//      stmt                stmt                        stmt
//      stmt                stmt                        stmt
//  else                } else {                    #else
//      stmt                stmt                        stmt
//      stmt                stmt                        stmt
//  final               }                           #endif
//
//  3.  缩进条件语句，如果 expr 要换行，请用操作符作为行的结束
//  if (expr)       if (expr)
//      stmt            stmt
//      stmt            stmt
//  endf            final
//  if (expr)       if (expr)
//      stmt            stmt
//      stmt            stmt
//  else            else
//      stmt            stmt
//      stmt            stmt
//  endf            final
//  if (expr)       if (expr)
//      stmt            stmt
//      stmt            stmt
//  elif (expr)     elif (expr)
//      stmt            stmt
//      stmt            stmt
//  else            else
//      stmt            stmt
//      stmt            stmt
//  endf            final
//
//  4.  标签条件语句，if == item 相当于定义了一个标签，可以用在任何标签可以使用的地方
//  if [expr] label == item statement
//  label == item == item statement
//  label == item statement
//  label == else statement
//
//  if [expr] label == item // 该形式不允许 if [expr] 语句嵌套，否则报错，该形式禁止书写大括号，因为仅仅是一个标签
//      ...
//  label == item
//      ...
//  label == else // 不简单使用 else 的原因是，当作为标签用作其他条件语句块中时，可能意外终止最近的一个if
//      ...
//
//  label == .value // 该形式仅仅是一个标签，不应用任何 if 语句的缩进规则
//      if l.escape_code == false
//          statement
//  label == else
//          string_push(s, c)
//          final
//
//  if == .value
//      if l.escape_code == false
//          statement
//  else // 导致语法错误
//          string_push(s, c)
//          final
//
//  5.  静态条件编译
//  #if expr
//  #endf
//
//  #if expr
//  #else
//  #endf
//
//  #if expr
//  #elif expr
//  #else
//  #endf
//
//  #if [expr] item, item
//  #elif item, item
//  #else
//  #endf
//
//  6. 条件表达式
//  let a = let if expr { stmt }
//  let a = let if expr { stmt } else { stmt }
//  let a = let if expr { stmt } else if expr { stmt } else { stmt }
//
//  let a = let if expr statement // let 条件表达式不能使用 then 系列关键字，包括在语句内部
//  let a = let if expr statement else statement
//  let a = let if expr statement
//      else if expr statement
//      else statement
//
//  let a = let if expr <\n>
//      statement
//      ...
//  else if expr <\n>
//      statement
//      ...
//  else <\n>
//      statement
//      ...
//
//  7. 两值逻辑（true 和 false，或任意两个值，包括两个值的枚举值）
//  if [boolexpr] == true then statement
//  if == else then statement
//
//  if [boolexpr] == true then statement
//  if == false then statement
//  if == else then statement // 报错
//
//  if [boolexpr] == true statement [else] statement
//  if [boolexpr] == true statement [else] statement
//  if [boolexpr] == true statement [else] statement
//
//  if [boolexpr] == true <\n>
//      statement
//      ...
//  if == else <\n>
//      statement
//      ...
//  void
//
//  let [boolexpr] statement else statement
//
//  8. 三值逻辑（小于、等于、大于，或任意三个值，包括三个值的枚举值）
//  if [a <> b] ?< statement // 该分支 this 值小于零
//  if ?= statement // 该分支 this 值为零
//  if ?> return value + this // 该分支 this 值大于零
//
//  if [a <> b] ?> statement
//  if == else statement
//
//  let [a <> b] ?< statement ?= statement ?> statement
//  let [a <> b] ?= statement else statement
//
//  ?< ?= ?> 可以看作是预定义的三个枚举常量值：
//  enum i08 {
//      ?<  =   -1
//      ?=  =   0
//      ?>  =   1
//  }
//

if [expr] let case { // final 标签定义在 if 语句块最后一条语句之后
case item, item:
case item:
case default:
}

if [expr] let label {
label item:
lable item:
lable default:
}

if [expr] let label {
label item, default:
label item:
}

if [expr] true expr else expr
if [expr] false expr else expr
if [expr <> expr] expr or expr else expr
let [expr] expr else expr
let [expr <> expr] expr or expr else expr

if [expr] item, item { // final 标签定义在 if 语句块最后一条语句之后
} elif item {
} elif item, item {
} else { // else 必须出现在最后，不能作为一个 item 出现在前头
}

if [expr] let label item, item { // 如果使用了 final 必须定义一个 final 标签
label item, default:
label item:
}

if [expr] let lable item { // 如果多个 if case 交杂，跳转目标有多个，额外的跳转需要使用 goto 语句
lable item, item:
lable item:
lable default:
}

if [impl_bstr[impl_b256[c]]] let case {
case .dquote:
    goto finish
case .bslash:
    l.escape_code = false
    if (lexer_escape(l) == false) {
case .invalid:
        return TOK_ERROR
    }
    c = l.cvalue
    if (l.escape_code == false) {
case default:
        string_push(s, c)
        case.break
    }
    let n unicode_to_utf8(c, string_end(s))
    if n == 0 return TOK_ERROR
    string_increase_size(s, n)
}

// 多个 if [expr] 分支语句的交叉
let c lexer_next_char(l)
if [impl_nbox[impl_b256[c]]] let label {
label .userlit:
    if lexer_userlit(l) label.break // final 表示当前 if [expr] 语句的结束
    return TOK_ERROR
label .lit_end:
    l->c = c label.break
label .letter:
    let p impl_boxt + ((c & 0x30) >> 4)
    if [(c -= p->subval) <= (p->irange & 0x0F)] let label_b {
        label_b true:
        if [impl_boxe[c + (p->irange >> 4)]] let label_c {
label default: label_b default: label_c default: return TOK_ERROR
            label_c .bin_lit: return lexer_bin_int(l)
            label_c .oct_lit: return lexer_oct_int(l)
            label_c .hex_lit: return lexer_hex_int(l)
            label_c .exponet, .imagine:
        }
    }
label .point:
    l.parse -= 1
label .underscore:
    c = '0'
label .digit:
    return prh_lexer_dec_lit(l, c)
}
l.ival32 = 0
return TOK_INT32

let c lexer_next_char(l) // 如何判断 final 所有跳转的目标地址？？？
if [impl_nbox[impl_b256[c]]] let label .userlit { // 可定义一个默认的 final 标签位置，其他的则需要手动 goto
    if lexer_userlit(l) label.break // final 表示当前 if [expr] 语句的结束，向下跳转到最近的一个 final 标签
    return TOK_ERROR
label .lit_end:
    l->c = c label.break
label .letter:
    let p impl_boxt + ((c & 0x30) >> 4)
    if [(c -= p->subval) <= (p->irange & 0x0F)] let label_b true {
        if [impl_boxe[c + (p->irange >> 4)]] let label_c default {
label default: label_b default: return TOK_ERROR
            label_c .bin_lit: return lexer_bin_int(l)
            label_c .oct_lit: return lexer_oct_int(l)
            label_c .hex_lit: return lexer_hex_int(l)
            label_c .exponet and .imagine:
        }
    }
label .point:
    l.parse -= 1
label .underscore:
    c = '0'
label .digit:
    return prh_lexer_dec_lit(l, c)
}
l.ival32 = 0
return TOK_INT32

def lexer_dquote(*lexer l return int) {
    let s l.svalue
    string_clear(s)
    for {
        let c lexer_next_char(l)
        if [impl_bstr[impl_b256[c]]] let label {
        label .dquote:
            goto label_finish
        label .bslash:
            l.escape_code = false
            if (lexer_escape(l) == false) {
        label .invalid: label_failed: something_wrong:
                return TOK_ERROR
            }
            c = l.cvalue
            if (l.escape_code == false) {
        label default:
                string_push(s, c) // 因为有没有结束的if分支，且 if == 仅仅是一个标签，缩进以未结束的if为准
                label.break
            }
            let n unicode_to_utf8(c, string_end(s))
            if (n == 0) return TOK_ERROR final
            string_increase_size(s, n)
        }
    }
label_finish:
    l.c = lexer_next_char(l)
    l.svalue.size = s.data - l.svalue.data
    return TOK_STRING
}

def oper_great(*lexer l >> int) {
    let c byte ? and o oper_gt
    if [impl_b256[(c = next(l))] == b256_operator] let label {
    label true: // >>   >=
        o = gret_oper(c)
        if [impl_b256[(c = next(l))] == b256_operator] let label_b {
        label_b true: // >>?  >=?
            if o != OPER_BIT_SHR return TOK_ERROR // >>=? 非法
            o = bshr_oper(c) // >>>  >>=
            if [impl_b256[(c = next(l))] == b256_operator] let label_c {
            label_c true: // >>>? >>=?
                if [o == OPER_BIT_CSHR && c == '='] let label_d {
                label_d false:
                    return TOK_ERROR // 不是 >>>= 的操作符都非法
                label_d true: // >>>=
                }
                if [impl_b256[(c = next(l))] == b256_operator] let label_e {
                label_e true: // >>>=?
                    return TOK_ERROR
                label_e default:
                    o = OPER_CSHR_ASSIGN
                }
            label_c default: // >>>END >>=END
            }
        label_b default: // >>END  >=END
        }
    label default: // >END
    }
    l->c = c
    return o
}

def oper_great(*lexer l >> int) {
    let c byte ? and o oper_gt
    if [impl_b256[next(l) => c] == b256_operator] let label_a true: // >>   >=
    o = gret_oper(c)
    if [impl_b256[next(l) => c] == b256_operator] let label_b true: // >>?  >=?
    if o != OPER_BIT_SHR return TOK_ERROR // >>=? 非法
    o = bshr_oper(c) // >>>  >>=
    if [impl_b256[next(l) => c] == b256_operator] let label_c true: // >>>? >>=?
    if [o == OPER_BIT_CSHR && c == '='] label_d false:
    return TOK_ERROR // 不是 >>>= 的操作符都非法
    label_d true: // >>>=
    if [impl_b256[next(l) => c] == b256_operator] let label_e true: // >>>=?
    return TOK_ERROR
    label_e default:
    o = OPER_CSHR_ASSIGN
    label_c default: // >>>END >>=END
    label_b default: // >>END  >=END
    label_a default: // >END
    l->c = c
    return o
}

if expr { stmt ... } // 条件语句块有两种大括号，一种是左大括号在表达式 expr 结束的同一行，第二种是表达式结束后是一个换行，第二种语句块以 ||| 结束，并且必须有相同的对齐
if expr break
if expr yield
if expr continue
if expr return stmt
if expr // 条件表达式之后没有跟随跳转语句，或起始大括号，都将使用缩进对齐方式解析语句块，因此大括号如果存在，必须与表达式的结尾在同一行
    stmt
    stmt

if (expr) return stmt
elif (expr)
    aaa bbb
    if (ccc) stmt fine
else
    stmt
    if (expr) stmt fine
    stmt
fine

if (expr)
    return stmt
elif (expr)
    aaa bbb
    if (ccc) stmt fine
else
    stmt
    if (expr) stmt fine
    stmt
fine

if [color] red {
    goto green
} else blue, yellow {
    goto &
} else green {
} else [&] {
}

if [color] .RED { // 使用break会跳出外层for循环
    goto .GREEN
} else .BLUE .YELLOW {
    goto &
} else .GREEN {

} else & {

}

defer_return:
    return

// 循环语句
//
//  1.  集合范围表示
//
//  [:] 全集，等价于
//  [0:$]
//  [:^3] 除去最后三个，等价于
//  [0:^3] 等价于
//  [0:$-3]
//  [1:3]
//
//  2.  循环的延迟执行
//

// for 必须加大括号，不能有省略形式，下面两行不允许
// for expr then stmt
// for then void // 无限空循环
for expr { stmt ... }
for { stmt ... }
for { stmt ... } while (expr)

// 函数支持默认参数，但不支持函数名重载，但支持第一个参数重载，但支持操作符重载+ - * / == != << >> & | [] % ^ <<< >>> []= .&，symmetric
// 禁止函数链式调用 a.getb().bfun()
// 定义展开函数：
// `macro (return int) {
//      `x = 32
//      return `x * 2
// }
// pop(q, free_func)
// pop(q, =>(x)free(x))

// __code_runtime_init
// __code_runtime_fini
// __system_entry_point
(+ 12 24 13)
(* 13 14 15)

(->> theme
     (symbol-name)
     (funcall (-flip #'concat) "-theme")
     (intern))

(intern (funcall (-flip #'concat) "-theme" (symbol-name theme)))

// 默认提供编译时类型信息，运行时如果需要提供类型反射信息，传入变量的同时会同时传入类型信息。
// print 函数的设计：print("a % b %\n", a, b) 会转换成
print(typestring, "a ")
print(typeinfo, a)
print(typestring, " b ")
print(typeinfo, b)
print(typestring, "\n")

//  0.  代码编写原则
//
// 不要过度的进行输入参数检查，也不要让程序用治标不治本的方法自动修正错误，这只会种下
// 更大的隐患。例如下面的例子，因为越界参数的调用，已经说明程序前面的逻辑发生了错误，隐
// 瞒得越久，越不容易找到真正导致错误的位置。很多人对自己的程序没有信心，觉得出错是理所
// 必然的事情，所以他们用尽一切办法在错误发生的时候予以挽救。而实际情况是，好的程序代
// 码，各部分逻辑清晰完备自洽，就像这个功能就只有这一种自然而然的正确写法，没有多余的代
// 码，更不需要检查各种边界条件维持程序的正确性。如果你的代码丑陋不堪，更可能是代码设计
// 的原因。
//      at (*IntArray a int i int) {
//          if i < 0 || i >= a.size then i = 0
//          return a.data[i]
//      }
//
// 相比在局部指标不治本的自动修正错误，在代码开发阶段就及早的将错误暴露出来，才是正确
// 的做法。例如上面的检查，更好的方法是写一个 assert。但是要主要正确使用 assert，
// assert 的使用一定不能影响正常的程序逻辑，也就是说，所有的 assert 语句必须是可以去
// 掉的，在 assert 的表达式中改变变量的值都是不允许的。另外，导致断言失败的原因必须
// 是程序错误，不能用 assert 去充当实际真正执行的代码逻辑的检查。
//      assert(i >= 0 && i < a.size)
//
// 在开发阶段，用 assert() 暴露错误直接让程序死掉，对于开发人员是最好的方案了。一个崩
// 溃不能继续执行的程序最好地揭示了程序中存在的问题，并且崩溃点离真正出错的位置越近，
// 越易于修正问题。而用欺骗的手法让程序继续运行，欺骗了机器也欺骗了自己。
//
// 开发阶段尽量多地给必要的代码加上运行时检查，就能够尽可能早的发现隐藏的问题。如果你
// 使用了一个第三方库，它频频弹出 assert 窗口，永远不要抱怨。你应该感谢库的设计人员，
// 是他们尽责指出了你自己代码中的问题。或许在发生 assert 的那一刻，你无法发觉附近的程
// 序哪里写错了，觉得 assert 毫无道理，甚至希望就地做一些判断阻断断言的再次失败。哦那
// 可真是一个危险的念头，真的这样干了，下次发生更为严重的错误时就不会是弹出 assert 窗
// 口，而是程序莫名其妙崩溃了。
//
// 不要滥用条件编译指令，这往往是引出问题的根源之一，滥用这些很容易导致多个版本的行为
// 不一致，错误很难查出。我们应该根据实际想表达的意思分类，把 #ifdef 出现的次数降低，
// 例如可用 FORDEBUG(p = 0;) 替代下面的条件编译：
//      free(p);
//      #ifdef _DEBUG
//      p = 0;
//      #endif
//
//  1.  在一个函数中执行一个回调函数的解耦简化
//
//  第一种情况，调用一个函数，其中一个参数是回调函数，且该函数会立即返回。这是将被调
//  函数实现为一个 soro 协程，被调函数被调用时自动分配一个自己使用的栈，需要回调的时
//  候直接yield让主调函数执行，然后主调函数继续切到被调函数，指定执行完毕。
//
//      array_find_and_erase(int_array, 32, func)
//
//      yield (i, elem) array_find_and_erase(int_array, 32) { 封装与开放的平衡，既封装又没对回调函数参数进行限制
//          printf("int array elem 32 index %d at %p erased\n", i, elem);
//      }
//
//  2.  代码各种简写形式，限制代码行的最大字节数1024个字节，代码以行为单位进行解析
//
//      port->action.head.opcode[PRH_TCPA_INDEX_OPEN_ACCEPT] = PRH_TCPA_OPEN_ACCEPT
//      port->action.head.opcode[PRH_TCPA_INDEX_OPEN_REQ] = PRH_TCPA_OPEN_REQ
//      port->action.head.opcode[PRH_TCPA_INDEX_TX_END] = PRH_TCPA_TX_END
//      port->action.head.opcode[PRH_TCPA_INDEX_FINISH] = PRH_TCPA_FINISH
//
//      port->action.head.opcode[PRH_TCPA_INDEX_..] = PRH_TCPA_#(OPEN_ACCEPT)
//      port->action.head.opcode[PRH_TCPA_INDEX_..] = PRH_TCPA_#(OPEN_REQ)
//      port->action.head.opcode[PRH_TCPA_INDEX_..] = PRH_TCPA_#(TX_END)
//      port->action.head.opcode[PRH_TCPA_INDEX_..] = PRH_TCPA_#(FINISH)
//
//  3.  scope_guard 语句块
//
//      def enter_read(*rwlock lock) scope_guard leave_read(lock) {
//          ...
//      }
//
//      scope_guard enter_read(rwlock) {
//          ... // 退出当前作用域后，会自动调用 leave_read(lock)
//      }
//
//  4.  函数参数的传递，函数参数可以设置对齐限制，编译器可以检查类型的对齐属性看是否满足要求
//
//      只有小于等于两个字长的命名类型才可以传值，其他都只能传指针，传指针的变量如果不想
//      修改其自身，可以使用语法 test(&copyof a)
//
//      基本类型 int reg sys_int sys_reg def ptr float 和枚举类型，可以显式传值或指针，传值(1)表示不修改，传指针表示修改，传指针需要声明为 *int
//      结构体类型总是传指针表示修改，声明为 *point，test(&point) test(point_ptr)，即使是双字长的结构体也只传一个指针，因为需要修改成员，传递一个成员指针和两个成员指针区别不大
//      如果不需要修改结构体，需要声明为 *imm point，不同的是小于等于双字长的结构体直接传递结构体内容（2），大于双字长的将内容拷贝到栈并传递地址
//      情况(1)在函数中变为传指针，可能（通过寄存器而不是通过栈传递的情况下）需要将寄存器中的值重新复制到栈中
//      结构体类型总是传指针，函数参数只允许 def *type_name 语法，如果不想修改提前复制一份副本，或通过 copyof 修改副本，如果函数本身不进行修改则无所谓
//      如果结构体声明为 def type_name @as int { }，将结构体当作基本类型使用，则可以显式传值或指针
//
//      def test(int a float b *int c **point p)
//      def test(*int p) // 不能修改 <<p，整数不能修改
//      def test(*point p) // 不能修改 <<p，结构体 point 不能修改
//      def test(**point p) // 不能修改 <<p，也不能修改 <<*p，结构体 point 不能修改，指针 *point 也不能修改
//      def test(*mut int p) // 可以修改 <<p
//      def test(*mut point p) // 可以修改 <<p
//      def test(*mut *point p) // 指针 *point 可以修改，结构体 point 不可修改
//      def test(*mut *mut point p) // 指针 *point 和结构体 point 都可以修改
//
//      不可修改指针不可以传给可修改指针；
//      复杂度很大，正确实现的难度很大，去掉不可修改和可修改指针的设计，只要传指针就认为会修改。
//
//      支持函数重载。
//      支持可选参数和命名参数，可以通过命名参数不按参数声明顺序传递参数。
//      不使用成员函数调用语法，所有函数调用都使用 C 函数调用方法。
//      vsym.field 语法仅用于结构体成员 -> 改成可以用于成员函数，但不能链式调用
//
//      "hello".print()
//
//  5.  函数内部，变量名不能覆盖
//
//  10. 协程的实现
//
// 一个函数一旦调用一个函数指针，整个函数栈大小就不再编译时确定，可规定指针函数最多使用1KB大小的栈。
// 一旦存在递归调用，整个函数栈大小就不再编译时确定，因为编译时无法得知递归深度，而且一个函数内部是
// 否存在递归也很难判断。因为当前函数中的函数可能调用上层函数，由上层函数触发递归调用链。
// 不管怎么样，叶子函数的调用栈大小是确定的，仅调用叶函数的函数栈大小也是确定的。
//
// 对于 64 位系统，进程虚拟空间足够大，每个协程可以映射一个足够大的内存来使用，并且按
// 需对内存进行实际提交。因为用户空间有 128T 可用，而每 1T 虚拟空间可以给100万个协程
// 每个协程都预留1MB空间。
//
// 对于 32 位系统，因为自己的编程语言可以知道每个函数需要的最大栈空间是多少，可以实际
// 分配对应的栈大小即可。对于递归调用的情况，每次递归调用再次给该函数分配对应大小的栈
// 空间之后才继续执行，相当于创建了同一个函数的多个实例，然后随着递归的进行而分配和释
// 放。
//
// 应当有多少寄存器由被调用者保存？
//
// 我从未见过关于调用者保存（caller-save）与被调用者保存（callee-save）寄存器最优比例的研究。对于不
// 需要跨函数调用保存的临时值，优先使用草稿（scratch）寄存器。不调用任何其他函数的函数（叶函数，leaf
// function），以及调用其他函数概率很低的函数（有效叶函数，effective leaf function），会倾向于使用草
// 稿寄存器。如果一个函数对别的函数有多次调用，或在循环内部调用别的函数，并且需要在这些函数调用之间
// 保存局部变量的值，那么使用被调用者保存寄存器会让函数变得更简单。如果被调用的函数需要使用同样的寄
// 存器，那么在速度上没有收益，但在代码大小上可能有收益。如果被调用的函数可以使用其他寄存器，那么速
// 度上也有收益。
//
// 由于叶函数最可能对性能至关重要，因此让草稿寄存器的数量达到叶函数典型所需的量，是合理的。另一方面，
// 会调用其他函数的函数往往有更多变量，因此需要更多寄存器。权衡这些考虑，我预计：对寄存器数量较少的
// 架构，草稿寄存器的最优比例在二分之一到三分之二之间；如果寄存器很充裕，则比例应当更低一些。
//
// 一些编译器具备全程序优化（whole-program optimization）能力，可以预期这类功能将来会更普遍。如果编
// 译器同时掌握调用者和被调用者双方的寄存器需求，它就可以给两个函数分配不同的寄存器，从而完全不需要
// 保存任何寄存器。在这种情况下，最优方案是：只为系统函数、设备驱动程序和库函数保留被调用者保存寄存
// 器。
//
// 未来 AVX-512 指令集中，向量寄存器的宽度将增加到 512 位，之后可能还会进一步增加到 1024 位或 2048
// 位。这些扩展将对 256 位 YMM 寄存器采用自动零扩展。因此，如果需要与现有代码保持兼容，对那些在未来
// 指令集中预计会变宽的寄存器赋予被调用者保存状态是没有意义的。

—— 中文编程语言
—— 块注释 —… 注释多行 …—
—— 乃 及 之 也 厂 巨 叵 上 下 占 卡 不 反 后 曰 云 丫 儿 而 人
—— 已 令 入 如 负 用 元 币 白 贝 北 几 王 半 兰 凹 凸 出 羊 气
—— 未 力 又 幺 去 么 工 右 式 土 士 至 于 老 手 存 舟 马 牛 弓
—— 衣 变 大 小 多 少 勺 天 口 中 火 山 石 田 木 禾 米 主 竹 车
—— 皮 斤 两 夫 失 头 无 勿 甲 申 龙 尖 古 克 另 门 生 的 由 次
—— 步 布 比 产 民 冬 各 个 广 光 闩 字 子 自 当 录 改 巴 符 赋
—— 导 引 因 女 在 考 着 者 书 牙 司 正 有 水 牟 看 戳 此 代 否
—— 我 氕 刀 毛 长 常 片 扯 爪 妥 月 欠 风 点 启 心 必 丘 目 电
—— 地 鸟 岛 归 每 没 类 东 西 南 就 艮 亘 青 黑 了 凡 方 丰 缶
—— 亏 才 寸 川 丸 义 孑 刃 叉 廿 卅 仄 区 匹 权 互 化 花 华 仅
—— 乏 从 仑 今 兄 凶 乌 为 尹 本 可 只 先 并 更 助 具 单 管 过
—— 卬 包 奔 边 表 别 部 参 仓 苍 操 册 差 呈 持 充 丑 揣 创 春
—— 等 第 调 叠 定 丁 丢 斗 度 决 断 觉 对 兑 夺 嗯 尔 发 法 范
—— 尬 该 盖 概 干 感 杠 高 告 搞 稿 格 给 跟 根 共 公 攻 勾 估
—— 故 固 瓜 挂 观 哈 还 含 夯 号 好 核 合 和 很 横 宏 红 换 会
—— 汇 混 或 即 基 集 见 间 建 将 交 解 囧 究 举 卷 绝 扣 控 空
—— 开 肯 扣 叩 库 夸 宽 匡 坤 昆 来 勒 棱 角 立 俩 连 列 留 咯
—— 搂 吕 律 率 乱 掠 寽 论 吗 蒙 迷 幂 密 免 秒 灭 乜 名 命 明
—— 谬 里 莫 末 某 谋 你 内 那 呢 奈 能 逆 拟 念 年 捏 凝 宁 诺
—— 喏 挪 偶 奇 派 排 判 旁 抛 陪 捧 批 辟 品 拼 凭 破 剖 析 普
—— 其 起 恰 且 切 请 穷 求 取 群 然 让 扰 绕 若 认 任 揉 弱 思
—— 散 啥 筛 删 闪 商 设 舍 谁 甚 省 是 使 受 收 守 首 数 术 属
—— 输 双 顺 说 斯 嗖 诉 速 算 选 随 遂 虽 所 它 抬 探 套 讨 特
—— 提 替 填 添 挑 挺 同 通 投 图 团 退 推 屯 囤 托 脱 拖 拓 哇
—— 瓦 外 歪 完 往 望 问 闻 物 系 现 限 项 向 效 些 形 行 型 修
—— 休 需 许 序 续 宣 旋 玄 学 寻 训 压 言 央 样 养 要 页 业 耶
—— 野 以 印 应 哟 拥 与 迂 余 原 预 约 越 允 运 咋 杂 载 哉 暂
—— 攒 藏 造 则 责 怎 曾 扎 摘 栈 展 掌 找 招 折 这 真 假 指 终
—— 周 逐 抓 拽 转 最 专 传 撰 写 装 状 准 捉 兹 总 奏 尊 遵 左
—— 坐 作 分 厘 毫 微 纳 皮 飞 阿 擒 点 幂 阿 波 次 得 衣 夫
—— 零 壹 贰 叁 肆 伍 陆 柒 捌 玖 拾 佰 仟 萬 億
—— 洞 幺 两 三 四 五 六 拐 八 勾
—— 〇 一 二 三 四 五 六 七 八 九 十 百 千 万 亿 兆（万亿）京（亿亿）10^4+4+4+4
—— 千 兆 吉 太 拍 艾 泽 尧 10^3+3+3+3+3+3+3+3  k M G T P E Z Y
—— 毫 微 纳 皮 飞 阿 仄 幺 10^-3-3-3-3-3-3-3-3 m u n p f a z y
—— 分米 dm 厘米 cm 毫米 mm 微米 um 纳米 nm 皮米 pm 飞米 fm 阿米 am 仄米 zm 幺米 ym
—— 十米dam 百米 hm 千米 km 兆米 Mm 吉米 Gm 太米 Tm 拍米 Pm 艾米 Em 泽米 Zm 尧米 Ym
—— ≠ ≤ ≥ √ × ± Ω Π ▲ ← → ↑ ↓ ÷ ×
—— ① ② ③ ④ ⑤ ⑥ ⑦ ⑧ ⑨ ⑩
—— ·、，。：；？！￥‘’“”（）【】《》
—— — — …… … … ··
—— +-*=~&|%#@{}
—— 1234567890 3f14159p10 +3f14p-10 -0f1 数曰三点一四一五九幂十二 数曰一〇〇〇万八零零零 数曰负零点一
——
——     12 从左到右    a:b 名字空间由代码包和文件内代码分块表示，代码分块的表示形如 :::time::: 代码包由一个文件夹组成
——     11 从左到右    a() a[] a.b a->b 函数调用，数组下标，成员访问
——     10 从右到左    -a +a ^a !a type a &a fal a sizeof a typeof a ->> <<-  not neg int &fal *int [2]int
——      9 从左到右    a.&b a->&b 返回成员地址，相当于(&)a.b
——      8 从左到右    a*b a/b a%b a&b a<<b a>>b   mul_op   --> <-- &^
——      7 从左到右    a+b a-b a|b a^b             add_op   |^
——      6 从左到右    a<b a>b a<=b a>=b           rel_op
——      5 从左到右    a==b a!=b
——      4 从左到右    a&&b
——      3 从左到右    a||b
——      2 从左到右    a?:b
——      1 从右到左    a=b a+=b a-=b a*=b a/=b a%=b a<<=b a>>=b a&=b a^=b a|=b
——      0 从左到右    a,b
——
—— 变量地址：取址
—— 指向内容：取值，给指向内容赋值：之指向内容
—— 数组下标：之|1|  之|2·3|
—— 成员访问：之，其 用于，曰 用于变量定义
—— 函数调用：施输出《你好，%，%，%》· 参数一 · 参数二 · 参数三，为了简洁，参数不能出现函数调用
—— 算术操作：加上 减去 乘以 除以 求余 取负 取正 位反 位与 位或 异或 左移 右移 循环左移 循环右移
—— 关系操作：大于 小于 等于 不等于 大于等于 小于等于
—— 逻辑操作：并且 或者 为真 为假
—— 赋值操作：昔{vsym} = expr，使用这个额外前缀，是为了明显查找到变量被赋值的地方
—— 字符常量：&a &b &&c #哈希 #空格 #响铃 #退格 #退出 #垂制 #制表 #回车 #换行 #00 #01 #02 #03 #09 #10 #20 #{f001}
—— 字串整数：立值 = &abcd   ‘长整数曰值 = &ab #换行
——
—— 开发级
—— 发行级
——
—— 宗 群 科 属 种 族 类 组
—— 敕 令 命 出 入 根 核 微
—— 故 求 得 设 函 数 之
—— 欲 求 其 微 分 之 式
—— 则 可 依 前 法 求 之 得 其 微 分 之 式 为
——
—— 打印前几位数列 咋整
—— 要行咧就
—— 要不行咧就
—— 整完了
—— 从 到
—— 嘀咕
——
—— 若为 开发级
—— 定义 _CRTDBG_MAP_ALLOC
—— 包含 stdlib
—— 包含 crtdbg
—— 为止
——
—— 若为
—— 不然
—— 否则
—— 为止
——
—— 若
—— 然
—— 则
—— 止
——
—— 函数     演算 撰 术 法 施
—— if       若 若是 如果 若 当
—— else if  然
—— else     则
—— for      此
—— break    终
—— continue 续
—— final    断
—— fallthrough 落
—— const    常
—— void     空
—— embed    嵌
—— let      立
—— pub      发 附公开属性
—— def      定 撰 函数，构 类型
—— return   返 回 乃还 终 结
—— yield    生
—— undefined ？？
—— strict   严 附严格规则
—— defer    延   
—— lambda
—— reflex
—— trait
—— static
—— or
—— this
—— type
—— import
—— scoped scope_guard
—— fer      址
—— der      值 之指向内容
—— todo
—— debug
—— alignof type         取对齐属性 类型
—— sizeof type          取类型大小 类型
—— offsetof type.offset 取成员偏移 类型之名称
——
—— E_ e_    错曰非法内存 错曰除零 错曰内存溢出  造错曰指定条件不能满足
—— __name__ ……名称……    语言保留名称
—— name_    栈指针偏移… 私有成员
—— 撰程序入口 返回 ’整数 附公开属性 { 返回 0 }
——
—— alignas(n)           附对齐属性|N|
—— "zeroinit"           附零初始化
—— "fastcall"           附快调约定
—— "cdecl"              附传栈约定
—— "stdcall"            附标准约定
——
—— abort()
—— panic()
—— assert(expr) debug assert(expr)
—— debug { stmt ... }
—— alignof(vsym)        取变量对齐 变量
—— sizeof(expr)         取变量大小 变量
—— typeof(expr)         取变量类型 变量
—— copyof(vsym)         施拷贝 变量
—— moveof(vsym)         施移动 变量
—— zeroof(vsym)         施全零 变量
—— fillof(vsym)         施填充 变量 · 10
——
—— bool byte char string none null true false unsigned
—— i08 i16 i32 i64 i128 i256 i512 int sys_int type error
—— r08 r16 r32 r64 r128 r256 r512 reg sys_reg
—— f08 f16 f32 f64 f128 f256 f512 float
—— d08 d16 d32 d64 d128 d256 d512 decimal
—— c08 c16 c32 c64 c128 c256 c512 complex
——
—— 布尔 字节 字符 字串 非值 空值 真 假
—— 整数 窄整 短整 宽整 长整 大整 巨整 超整 机整
—— 正数 窄正 短正 宽整 长正 大正 巨正 超整 机正
—— 定点 窄定 短定 宽定 长定 大定 巨定 超定
—— 浮点 窄浮 短浮 宽浮 长浮 大浮 巨浮 超浮
—— 复数 窄复 短复 宽复 长复 大复 巨复 超复
——
—— 整数 单字节整数 双字节 四字节 八字节
—— 正数 单字节正数
—— 定点 定点
—— 浮点 单字节浮点
—— 复数 单字节复数
——
—— 若 条件 { 返回 表达式 }
—— 若 条件 { 表达式 } 然若 ……
—— 若 条件 { 表达式 } 不然 { 表达式 }
——
—— 如若 条件 { 返回 表达式 }
—— 如若 条件 { 表达式 } 然若 ……
—— 如若 条件 { 表达式 } 不然 { 表达式 }
——
—— 撰程序入口 返回 ’整数 附公开属性 { 返回 0 }
—— 编译常量·套接字模式·异步
——
——「」『』〈〉《》（）‹› « » … ‖／‥≈﹦≤﹤≥≠<﹢﹟﹡^－×±#&%⇥⇤⇵↕↔←↓↖↙↗↑↘∪⊥∠∟∥
—— ≡﹙﹚﹛－#^‰／﹡～±×&%‱﹟﹢∽＋÷*/﹠﹣∫∬∯∞∑∩∶∷∠⌒⊥∵∈∏∧∰∭∮∝∨∪•∴∥⊕
—— ⁹⋛⊰⊿⊙√㏒⊱⋘⋙⋚㏑∟½¼¾▕━◦‥；．，…‖﹒？′～ˉ•﹖﹌ˋ！‵ˆ﹐﹔﹗´＿﹕﹑ˇ‘︰¯¿¡﹍〒
—— ﹉﹎﹊￣﹁﹂¯＿―♭♮♩♪℅⚕℃¥£′㎜㏎㏄¤℉$₩″㎝㎎㏕₠₡○㎏㎞㎡¢€°₢₥₨₭₰￡
——
—— ≠ ≤ ≥ √ ± Ω Π ▲ ← → ↑ ↓ ÷×+-%
—— = ≠ < ≤ > ≥
—— ① ② ③ ④ ⑤ ⑥ ⑦ ⑧ ⑨ ⑩
—— ·、，。：；？！￥‘’**-“”（）【】《》、、、、
—— — — …… … … ·· ‥
—— +-*=~&|%#@{} … … ··
—— +-*÷%=|&【】（）… …
——
—— 造点 { ’浮点 横坐标 竖坐标 }
——
—— 造数组 @元素类型 常量‘整数曰大小 {
——    |大小|元素类型 元素
—— }
——
—— 撰传输协议轮询 *文件 *套接字 *轮询表 返回 ’轮询 捕获|参数·其二·其三| 附对齐属性|十六| {
——     立’轮询 = ？？
——     立*套接曰一 附对齐属性|缓存行其长| = 套接字
——     立’字节曰二 = ？？
——     立’整数曰状态 = ？？
——     立状态 = 0xffff
——     施等待 文件 · 套接字 · 时间
——     昔状态 = 施加载套接状态 套接字
——     如若 状态 等于 传输协议其监听状态 {
——          返回 施监听轮询 套接字
——     }
—— }
——
—— 撰程序入口 ’整数曰长度 **字节曰参数 返回 ’整数 {
——     返回 0
—— }
——
—— 撰弹出 *空闲队列 ’块尾偏移 返回 *队列内存块 附公开属性 {
——     如若 空闲队列之空闲块计数 小于等于 0 返回 空值
——     立*队列内存块曰空闲块 = ？？
——     如若 空闲队列之空闲块计数 等于 1 {
——         昔空闲块 = 施查找内存块起始 空闲队列之头元素 · 块尾偏移
——         昔空闲队列之头元素 = 昔空闲队列之尾元素 = 空值
——     } 不然 {
——         如若 空闲队列之头元素之|0| 等于 队列内存块尾值 {
——             昔空闲块 = 施队尾找队块 空闲队列之头元素 · 块尾偏移
——             昔空闲队列之头元素 = **空类 空闲队列之头元素之|1|
——         } 不然 {
——             昔头内存块 = 取值 空闲队列之头元素
——             昔空闲队列之头元素 = ~ 加上 1
——             施调试断言 空闲块 不等于 空值 并且 空闲块 不等于 队列内存块尾值
——             立’整数 = 1 加上（2 减去 3）乘以（4 除以 5）
——         }
——     }
——     昔空闲队列之空闲计数 = ~ 减去 1
——     返回 空闲块
—— }
——
