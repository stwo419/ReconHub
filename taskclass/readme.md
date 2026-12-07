关于sqlite数据库的字段说明

字段名	类型	说明	取值范围

task_id	TEXT	任务唯一主键，采用时间 + 随机串形式生成，用于关联网络消息、文件目录、子进程	全局唯一字符串，不可重复

state	INTEGER	任务状态机标识	0：排队等待
                                1：重建执行中
                                2：任务成功
                                3：任务失败

input_type	INTEGER	输入数据类型	0：图片序列
                                    1：视频文件（需要 FFmpeg 抽帧）
sample_interval	INTEGER	视频抽帧间隔，单位：秒；图片输入模式下该字段无业务作用	≥0，图片任务固定填 0
quality_level	INTEGER	重建质量档位，控制 COLMAP 重建参数	0：低质量（快速调试）
                                                            1：中等质量（默认）
                                                            2：高质量（稠密重建，耗时久）
input_dir	TEXT	原始上传文件目录，存放客户端上传原图 / 原视频，只读，预处理不会修改该目录内容	WSL 绝对路径
work_dir	TEXT	预处理工作目录，存放抽帧图像、清晰度筛选后的合格图像，作为 COLMAP 的输入源	WSL 绝对路径
result_dir	TEXT	重建结果输出目录，保存稀疏点云、稠密点云、OBJ/PLY 模型文件，客户端从该目录下载结果	WSL 绝对路径
log_file_path	TEXT	任务完整日志文件路径；长日志不入库，仅保存文件路径，避免数据库膨胀	WSL 绝对路径
create_time	TEXT	任务提交时间	格式：yyyy-MM-dd HH:mm:ss
finish_time	TEXT	任务结束时间，成功 / 失败时写入，运行 / 排队阶段为 NULL	格式：yyyy-MM-dd HH:mm:ss / NULL
err_msg	TEXT	简短错误摘要，仅任务失败时填写，用于前端展示报错信息；任务成功时为 NULL	简短文本 / NULL