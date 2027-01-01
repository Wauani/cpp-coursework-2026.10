#pragma once
class Mat
{
  private:
    double* p_Data;
    int R, C;

  public:
    Mat();
    Mat(const double* pData, int row, int col);
    Mat(const Mat& m);
    Mat(int row, int col);
    ~Mat();
    void create(int row, int col);
    void load(const Mat& m);
    void load(const double* pData, int row, int col);
    void destroy();
    bool isAllocated() const;
    double* convertTo() const;
    Mat(const Mat& m, int r1, int c1, int r2, int c2);
    Mat clone() const;
    Mat getCol(int c) const;
    Mat getRow(int r) const;
    void setCol(const double* pData, int c);
    void setRow(const double* pData, int r);
    Mat getSubMat(int r1, int c1, int r2, int c2) const;
    int cols() const;
    int rows() const;
    void copyTo(Mat& m) const;
    void copyTo(Mat& m, int r1, int c1, int r2, int c2) const;
    Mat diag() const;
    Mat eye(int n);
    Mat ones(int row, int col);
    double sum() const;
    double sum(int r1, int c1, int r2, int c2) const;
    double* sumInRow() const;
    double* sumInCol() const;
    double get(int r, int c) const;
    void set(double data, int r, int c);
    Mat transpose() const;
    Mat plus(const Mat& m) const;
    Mat minus(const Mat& m) const;
    Mat mult(const Mat& m) const;
    Mat div(const Mat& m) const;
    bool same(const Mat& m) const;
    Mat matchInRow(const Mat& m) const;
    Mat matchInCol(const Mat& m) const;
    Mat& operator=(const Mat& m);
};