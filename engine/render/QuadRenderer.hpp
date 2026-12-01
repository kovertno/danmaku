#ifndef QUAD_RENDERER_HPP
#define QUAD_RENDERER_HPP

namespace engine {

	class QuadRenderer {
	private:
		unsigned int m_vao {0};
		unsigned int m_vbo {0};
		unsigned int m_ebo {0};

	public:
		QuadRenderer() = default;
		~QuadRenderer();

		QuadRenderer(const QuadRenderer&) = delete;
		QuadRenderer& operator=(const QuadRenderer&) = delete;

		void Init();
		void Draw() const;
	};

}

#endif