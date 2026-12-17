import numpy as np

class SimpleKMean:
    def __init__(self,k=2,max_iters=20):
        self.k=k;
        self.max_iters=max_iters;
        self.centers=None

    def fit(self,X):
        n_samples,n_feqatures=X.shape

        np.random.seed(42)
        random_indices=np.random.choice(n_samples,self.k,replace=None)
        self.centers=X[random_indices].copy()

        for _ in range(self.max_iters):
            clusters=[[] for _ in range(self.k)]
            labels=[]

            for i,x in enumerate(X):
                distances=[np.sqrt(np.sum((x-c)**2)) for c in self.centers]

                closest_cluster=np.argmin(distances)

                clusters[closest_cluster].append(x)
                labels.append(closest_cluster)

            new_centers=[]
            for center in clusters:
                if len(center)>0:
                    new_centre=np.mean(center,axis=0)
                else:
                    new_centre=self.centers[len(new_centers)]

                new_centers.append(new_centre)

            new_centers=np.array(new_centers)

            if np.allclose(self.centers, new_centers):
                break

            self.centers=new_centers

        return np.array(labels)

    def predict(self,X):
        labels=[]
        for x in X:
            distance=[np.sqrt(np.sum((x-c)**2)) for c in self.centers]
            labels.append(np.argmin(distance))
        return np.array(labels)


if __name__ == "__main__":
    # 模拟数据：6 个样本，每个样本 2 个特征
    # 前 3 个点偏小，后 3 个点偏大
    X = np.array([
        [1.0, 1.2],
        [1.5, 1.8],
        [0.8, 0.9],
        [8.0, 8.5],
        [8.5, 9.0],
        [7.8, 8.1]
    ])

    # 初始化手写模型，分成 2 类
    model = SimpleKMean(k=2)
    labels = model.fit(X)

    print("样本归属类别结果 (0 或 1):")
    print(labels)

    print("\n收敛后的两个中心坐标:")
    print(model.centers)

    # 预测新数据
    test_point = np.array([[1.2, 1.0], [9.0, 9.0]])
    print("\n新数据预测所属簇:")
    print(model.predict(test_point))
