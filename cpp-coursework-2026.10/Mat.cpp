#include "Mat.h"

Mat::Mat()
{
    p_Data = nullptr;
    R = C = 0;
}

Mat::Mat(const double* pData, int row, int col)
{
    p_Data = nullptr;
    R = C = 0;
    if (pData == nullptr || row <= 0 || col <= 0)
        return;

    p_Data = new double[row * col];
    for (int i = 0; i < row * col; i++)
    {
        p_Data[i] = pData[i];
    }
    R = row;
    C = col;
}

Mat::Mat(const Mat& m)
{

    R = m.R;
    C = m.C;
    p_Data = new double[R * C];

    for (int i = 0; i < R * C; i++)
    {
        p_Data[i] = m.p_Data[i];
    }
}

Mat::Mat(int row, int col)
{
    p_Data = nullptr;
    create(row, col);
}

Mat::~Mat()
{
    delete[] p_Data;
    p_Data = nullptr;
    R = C = 0;
}

void Mat::create(int row, int col)
{
    if (row < 0 || col < 0)
        return;
    delete[] p_Data;
    p_Data = nullptr;

    p_Data = new double[row * col]{};
    R = row;
    C = col;
}

void Mat::load(const Mat& m)
{
    if (this == &m)
        return;
    create(m.R, m.C);
    for (int i = 0; i < R * C; i++)
    {
        p_Data[i] = m.p_Data[i];
    }
}

void Mat::load(const double* pData, int row, int col)
{
    if (pData == nullptr || row <= 0 || col <= 0)
        return;

    create(row, col);

    for (int i = 0; i < row * col; i++)
    {
        p_Data[i] = pData[i];
    }
    R = row, C = col;
}

void Mat::destroy()
{
    delete[] p_Data;
    p_Data = nullptr;
    R = C = 0;
}

bool Mat::isAllocated() const
{
    return p_Data != nullptr;
}

double* Mat::convertTo() const
{
    if (p_Data == nullptr)
        return nullptr;
    double* p = new double[R * C];
    for (int i = 0; i < R * C; i++)
    {
        p[i] = p_Data[i];
    }
    return p;
}

Mat::Mat(const Mat& m, int r1, int c1, int r2, int c2) : Mat()
{
    if (!m.isAllocated() || r1 < 0 || c1 < 0 || r2 >= m.R || c2 >= m.C || r1 > r2 || c1 > c2)
    {
        return;
    }

    create(r2 - r1 + 1, c2 - c1 + 1);

    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            p_Data[i * C + j] = m.p_Data[(r1 + i) * m.C + (c1 + j)];
        }
    }
}

/*
                                0	1	2	3	4	5 C
0
1
2
3
4
5


R
*/

Mat Mat::clone() const
{
    Mat mat(*this);
    return mat;
}

Mat Mat::getCol(int c) const
{
    if (p_Data == nullptr || c < 0 || c >= C)
        return Mat();
    return Mat(*this, 0, c, R - 1, c);
}

Mat Mat::getRow(int r) const
{
    if (p_Data == nullptr || r < 0 || r >= R)
    {
        return Mat();
    }

    return Mat(*this, r, 0, r, C - 1);
}

void Mat::setCol(const double* pData, int c)
{
    if (pData == nullptr || p_Data == nullptr || c < 0 || c >= C)
        return;

    for (int r = 0; r < R; r++)
    {
        p_Data[r * C + c] = pData[r];
    }
}

void Mat::setRow(const double* pData, int r)
{
    if (pData == nullptr || p_Data == nullptr || r < 0 || r >= R)
        return;

    for (int c = 0; c < C; c++)
    {
        p_Data[r * C + c] = pData[c];
    }
}

Mat Mat::getSubMat(int r1, int c1, int r2, int c2) const
{
    if (p_Data == nullptr || r1 < 0 || c1 < 0 || r2 >= R || c2 >= C || r1 > r2 || c1 > c2)
        return Mat();
    return Mat(*this, r1, c1, r2, c2);
}

int Mat::cols() const
{
    return C;
}

int Mat::rows() const
{
    return R;
}

void Mat::copyTo(Mat& m) const
{
    if (this == &m)
    {
        return;
    }
    m.load(*this);
}

void Mat::copyTo(Mat& m, int r1, int c1, int r2, int c2) const
{
    if (!isAllocated() || R <= 0 || C <= 0 || r1 < 0 || c1 < 0 || r2 < r1 || c2 < c1 || r2 > R || c2 > C)
    {
        m.destroy();
        return;
    }
    Mat sub = getSubMat(r1, c1, r2, c2);
    m.load(sub);
}

Mat Mat::diag() const
{
    if (p_Data == nullptr)
        return Mat();
    int len = (R < C) ? R : C;
    Mat temp(1, len);
    for (int i = 0; i < len; i++)
    {
        temp.p_Data[i] = this->p_Data[i * C + i];
    }
    return temp;
}

Mat Mat::eye(int n)
{
    if (n <= 0)
        return Mat();
    Mat temp(n, n);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            temp.p_Data[i * n + j] = (i == j) ? 1.0 : 0.0;
        }
    }
    return temp;
}

Mat Mat::ones(int row, int col)
{
    Mat temp(row, col);
    for (int i = 0; i < row * col; i++)
    {
        temp.p_Data[i] = 1;
    }
    return temp;
}

double Mat::sum() const
{
    double total = 0.0;

    for (int i = 0; i < R * C; i++)
    {
        total += p_Data[i];
    }

    return total;
}

double Mat::sum(int r1, int c1, int r2, int c2) const
{
    Mat temp(*this, r1, c1, r2, c2);
    return temp.sum();
}

double* Mat::sumInRow() const
{
    double* temp = new double[C]{};
    for (int i = 0; i < C; i++)
    {
        for (int j = 0; j < R; j++)
        {
            temp[i] += p_Data[j * C + i];
        }
    }
    return temp;
}

double* Mat::sumInCol() const
{
    double* temp = new double[R]{};

    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            temp[i] += p_Data[i * C + j];
        }
    }

    return temp;
}

double Mat::get(int r, int c) const
{

    if (r < 0 || r >= R || c < 0 || c >= C)
    {
        return 0;
    }

    return p_Data[r * C + c];
}

void Mat::set(double data, int r, int c)
{
    if (r >= R || c >= C || c < 0 || r < 0)
        return;
    p_Data[r * C + c] = data;
}

Mat Mat::transpose() const
{
    Mat temp(C, R);

    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            temp.p_Data[j * R + i] = p_Data[i * C + j];
        }
    }

    return temp;
}

Mat Mat::plus(const Mat& m) const
{
    if (R != m.R || C != m.C)
        return Mat();

    Mat out(R, C);
    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            out.p_Data[i * C + j] = p_Data[i * C + j] + m.p_Data[i * C + j];
        }
    }
    return out;
}

Mat Mat::minus(const Mat& m) const
{
    if (R != m.R || C != m.C)
        return Mat();

    Mat out(R, C);
    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            out.p_Data[i * C + j] = p_Data[i * C + j] - m.p_Data[i * C + j];
        }
    }
    return out;
}

Mat Mat::mult(const Mat& m) const
{
    if (R != m.R || C != m.C)
        return Mat();

    Mat out(R, C);
    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            out.p_Data[i * C + j] = p_Data[i * C + j] * m.p_Data[i * C + j];
        }
    }
    return out;
}

Mat Mat::div(const Mat& m) const
{
    if (R != m.R || C != m.C)
        return Mat();

    Mat out(R, C);

    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            if (m.p_Data[i * C + j] == 0)
            {
                return Mat();
            }

            out.p_Data[i * C + j] = p_Data[i * C + j] / m.p_Data[i * C + j];
        }
    }

    return out;
}

bool Mat::same(const Mat& m) const
{
    if (R != m.R || C != m.C)
        return false;

    for (int i = 0; i < R * C; i++)
    {
        if (p_Data[i] != m.p_Data[i])
            return false;
    }

    return true;
}

Mat Mat::matchInRow(const Mat& m) const
{
    if (C != m.C)
        return Mat();

    Mat out(R + m.R, C);

    for (int i = 0; i < R * C; i++)
    {
        out.p_Data[i] = p_Data[i];
    }

    for (int i = 0; i < m.R * C; i++)
    {
        out.p_Data[R * C + i] = m.p_Data[i];
    }

    return out;
}

Mat Mat::matchInCol(const Mat& m) const
{
    if (R != m.R)
        return Mat();

    Mat out(R, C + m.C);

    for (int i = 0; i < C + m.C; i++)
    {
        for (int j = 0; j < R; j++)
        {
            if (i < C)
            {
                out.p_Data[j * out.C + i] = p_Data[j * C + i];
            }
            else
            {
                out.p_Data[j * out.C + i] = m.p_Data[j * m.C + (i - C)];
            }
        }
    }

    return out;
}

Mat& Mat::operator=(const Mat& m)
{
    if (this != &m)
    {
        load(m);
    }

    return *this;
}