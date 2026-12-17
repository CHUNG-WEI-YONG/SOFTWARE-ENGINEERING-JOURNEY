import torch
from d2l import torch as d2l

def corr2d_multi_in(X,k):
    return sum(d2l.corr2d(x,k_slice) for x,k_slice in zip(X,k))

def corr2d_multi_in_out(X,K):
    return torch.stack([corr2d_multi_in(X,k) for k in K],0)

def corr2d_multi_in_out_1x1(X,K):
    c_i,h,w=X.shape
    c_o=K.shape[0]
    X.reshape(c_i,(h*w))
    K.reshape((c_o,c_i))
    y=torch.matmul(X,K)
    return y.reshape((c_o,h,w))

X=torch.normal(0,1,(3,3,3))
K=torch.normal(0,1,(2,3,1,1))

Y1=corr2d_multi_in_out_1x1(X,K)
Y2=corr2d_multi_in_out(X,K)
assert float(torch.abs(Y1-Y2).sum())<1e-6


import torch
import torch.nn as nn
import torch.nn.functional as F

# 假设：批量大小 batch=2，句子长度 seq_len=5，每个词的主干道维度 d_model=1024
batch_size, seq_len, d_model = 2, 5, 1024
x = torch.randn(batch_size, seq_len, d_model)  # 形状: (2, 5, 1024)


# ==========================================
# 1. 传统 Transformer 的 FFN (GPT-2 / BERT)
#    规则: 2 个权重矩阵, d_ff = 4 * d_model
# ==========================================
class ClassicFFN(nn.Module):
    def __init__(self, d_model):
        super().__init__()
        d_ff = 4 * d_model  # 1024 * 4 = 4096
        self.w1 = nn.Linear(d_model, d_ff, bias=False)  # 升维: 1024 -> 4096
        self.w2 = nn.Linear(d_ff, d_model, bias=False)  # 降维: 4096 -> 1024

    def forward(self, x):
        # 1. 变宽: (2, 5, 1024) -> (2, 5, 4096)
        h = self.w1(x)
        # 2. 非线性激活
        h = F.gelu(h)
        # 3. 压回主干道维度: (2, 5, 4096) -> (2, 5, 1024)
        out = self.w2(h)
        return out


# ==========================================
# 2. 现代大模型的 SwiGLU FFN (LLaMA / Qwen)
#    规则: 3 个权重矩阵, d_ff = (8/3) * d_model
# ==========================================
class SwiGLUFFN(nn.Module):
    def __init__(self, d_model):
        super().__init__()
        # 计算 (8/3) * 1024 ≈ 2730，工程上通常取 128 或 256 的整数倍方便 GPU 加速
        d_ff = int((8 / 3) * d_model)  # 2730 (实际模型如 LLaMA 会对齐到 2816)

        # 3 个权重矩阵：两个负责升维，一个负责降维
        self.w_gate = nn.Linear(d_model, d_ff, bias=False)  # 门控分支: 1024 -> 2730
        self.w_up = nn.Linear(d_model, d_ff, bias=False)    # 数值分支: 1024 -> 2730
        self.w_down = nn.Linear(d_ff, d_model, bias=False)  # 降维还原: 2730 -> 1024

    def forward(self, x):
        # 1. 两条路径同时变宽到 2730，然后做逐元素门控相乘: (2, 5, 1024) -> (2, 5, 2730)
        gate = F.silu(self.w_gate(x))  # SiLU (Swish) 激活函数充当“阀门”
        val = self.w_up(x)             # 另一路特征值
        h = gate * val                 # 逐元素相乘，形状仍是 (2, 5, 2730)

        # 2. 压回主干道维度: (2, 5, 2730) -> (2, 5, 1024)
        out = self.w_down(h)
        return out


# ==========================================
# 运行与参数量对比
# ==========================================
classic_ffn = ClassicFFN(d_model)
swiglu_ffn = SwiGLUFFN(d_model)

y1 = classic_ffn(x)
y2 = swiglu_ffn(x)

print("输入张量形状:      ", x.shape)
print("ClassicFFN 输出形状:", y1.shape)
print("SwiGLUFFN 输出形状: ", y2.shape)
print("-" * 45)
print(f"ClassicFFN 总参数量: {sum(p.numel() for p in classic_ffn.parameters()):,}")
print(f"SwiGLUFFN  总参数量: {sum(p.numel() for p in swiglu_ffn.parameters()):,}")