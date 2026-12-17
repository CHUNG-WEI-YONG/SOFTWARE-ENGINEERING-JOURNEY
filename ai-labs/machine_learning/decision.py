class Node:
    def __init__(self,feature=None,threshold=None,left=None,right=None,*,value=None):
        self.feature = feature        # Index of feature to split on
        self.threshold = threshold    # Value threshold for splitting
        self.left = left              # Left subtree (X[feature] <= threshold)
        self.right = right            # Right subtree (X[feature] > threshold)
        self.value = value            # Class label if this node is a leaf

    def is_leaf(self):
        return self.value is not None

    

class SimpleDecisionTree:
    def __init__(self,max_depth=3):
        self.max_depth=max_depth
        self.root=None

    def fit(self,X,Y):
       self.root=self.build_tree(X,Y,depth=0)

    def _gini(self,y):
        total=len(y);

        if total==0:
            return 0
        counts={}
        for label in y:
            counts[label]=counts.get(label,0)+1
        return 1.0- sum((count/total)**2 for count in counts.values())

    def _split(self,X,Y,feature_index,threshold):
        left_x,left_y=[],[]
        right_x,right_y=[],[]

        for row,label in zip(X,Y):
            if row[feature_index ]<=threshold:
                left_x.append(row)
                left_y.append(label)
            else:
                right_x.append(row)
                right_y.append(label)
        return left_x, left_y, right_x, right_y

    def _best_split(self,x,y):
        best_gini=float("inf")
        best_feat,best_thresh=None,None
        n_features=len(x[0])

        for feat in range(n_features):
            thresholds = set(row[feat] for row in x)
            for t in thresholds:
                _, left_y, _, right_y = self._split(x, y, feat, t)
                if not left_y or not right_y:
                    continue
                # Weighted average Gini impurity
                w_gini = (len(left_y) * self._gini(left_y) + len(right_y) * self._gini(right_y)) / len(y)
                if w_gini < best_gini:
                    best_gini = w_gini
                    best_feat = feat
                    best_thresh = t

        return best_feat, best_thresh

    def build_tree(self,X,Y,depth):
        if depth>=self.max_depth or len(set(Y))<=1:
            most_common=max(set(Y),key=Y.count)
            return Node(value=most_common)

        feat,thres=self._best_split(X,Y)
        if feat is None:
            return Node(value=max(set(Y),key=Y.count))

        left_x,left_y,right_x,right_y=self._split(X,Y,feat,thres)
        left_child=self.build_tree(left_x,left_y,depth=depth+1)
        right_child=self.build_tree(right_x,right_y,depth=depth+1)

        return Node(feature=feat,threshold=thres,left=left_child,right=right_child)

    def _predict_row(self,node:Node,row):
        if node.is_leaf():
            return node.value
        if row[node.feature]<=node.threshold:
            return self._predict_row(node.left,row)
        return self._predict_row(node.right,row)

    def predict(self,x):
        return [self._predict_row(self.root,row) for row in x]
    

def test_pure_split():
    """Verify that perfectly separable 1D data splits with 100% accuracy."""
    # Feature: [Score], Label: 0 (Fail) if score <= 50, 1 (Pass) if score > 50
    X_train = [[30], [45], [50], [60], [75], [90]]
    y_train = [0, 0, 0, 1, 1, 1]

    clf = SimpleDecisionTree(max_depth=2)
    clf.fit(X_train, y_train)

    X_test = [[20], [50], [51], [85]]
    preds = clf.predict(X_test)
    
    assert preds == [0, 0, 1, 1], f"Expected [0, 0, 1, 1], but got {preds}"
    print("test_pure_split passed!")

def test_multidimensional_data():
    """Verify 2D input evaluation."""
    # Features: [Age, Income in thousands], Label: Buy Car (1) or Not (0)
    X_train = [
        [18, 15],  # 0
        [22, 20],  # 0
        [35, 80],  # 1
        [40, 95],  # 1
        [50, 60],  # 1
        [19, 90],  # 0
    ]
    y_train = [0, 0, 1, 1, 1, 0]

    clf = SimpleDecisionTree(max_depth=3)
    clf.fit(X_train, y_train)

    X_test = [[38, 85], [20, 18]]
    preds = clf.predict(X_test)
    assert preds == [1, 0], f"Expected [1, 0], but got {preds}"
    print("test_multidimensional_data passed!")

if __name__ == "__main__":
    test_pure_split()
    test_multidimensional_data()
    print("All tests completed successfully.")

    
        